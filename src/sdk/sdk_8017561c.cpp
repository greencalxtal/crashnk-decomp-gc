// Dolphin SDK: AI (audio interface), retail .text 0x8017561C..0x80175EC8
// (AIInitDMA .. __AI_SRC_INIT). Written from the retail asm, not byte-matched:
// the audio-stack switch in __AICallbackStackSwitch is not expressible in C.
// Data: .sdata 0x80297420..0x80297428 (__AIVersion), .sbss 0x80297728..0x80297760.
// The AI callback slots are __PADUnknown720 (AISCallback) and __PADRumbleDisabled
// (AIDCallback); Pad.c defines them under the PAD names.

#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>
#include <dolphin/os.h>

#ifdef __cplusplus
extern "C" {
#endif

const char* __AIVersion = "<< Dolphin SDK - AI\trelease build: Sep  5 2002 05:34:25 (0x2301) >>";

// .sbss 0x80297728..0x80297760
static u8* __AI_stack;       // 0x80297728: stack for DMA callbacks (AIInit argument)
static u32 __AI_saved_sp;    // 0x8029772C: sp saved by the stack switch
static BOOL __AI_init_flag;  // 0x80297730
static BOOL __AI_busy;       // 0x80297734: DMA callback in progress
// 0x80297738..0x80297760: five 64-bit sample-timing constants (A, C, E, F, B)
static u64 __AI_src_tab[5];

extern AISCallback __PADUnknown720;
extern AIDCallback __PADRumbleDisabled;

static void __AISHandler(__OSInterrupt interrupt, OSContext* context);
static void __AIDHandler(__OSInterrupt interrupt, OSContext* context);
static void __AICallbackStackSwitch(AIDCallback callback);
static void __AI_set_stream_sample_rate(u32 rate);
static void __AI_SRC_INIT(void);
u32 fn_801757AC(void);
u32 fn_8017589C(void);
u32 fn_80175984(void);
u8 fn_801759B0(void);
u8 fn_801759DC(void);
void fn_80175B58(void);

// AI_CONTROL bits used here: 0x1 play, 0x2 stream rate, 0x20 sample count reset,
// 0x40 DSP rate, 0x8 interrupt ack. Volumes: AI_VOLUME low byte left, next byte right.

void AIInitDMA(u32 start_addr, u32 length) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    __DSPRegs[24] = (__DSPRegs[24] & ~0x3FF) | (start_addr >> 16);
    __DSPRegs[25] = (__DSPRegs[25] & 0xFFFF001F) | (start_addr & 0xFFFF);
    __DSPRegs[27] = (__DSPRegs[27] & 0xFFFF8000) | ((length >> 5) & 0xFFFF);
    OSRestoreInterrupts(enabled);
}

void AIStartDMA(void) {
    __DSPRegs[27] |= 0x8000;
}

void AIStopDMA(void) {
    __DSPRegs[27] &= ~0x8000;
}

u32 fn_801757AC(void) {
    return __AIRegs[AI_CONTROL] & AI_CONTROL_PLAY_STATE;
}

void AISetStreamPlayState(u32 state) {
    u8 right, left;
    BOOL enabled;

    if (state == fn_801757AC()) {
        return;
    }
    if (fn_80175984() == 0 && state == 1) {
        right = fn_801759DC();
        left = fn_801759B0();
        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);
        enabled = OSDisableInterrupts();
        __AI_SRC_INIT();
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
        __AIRegs[AI_CONTROL] |= 0x1;
        OSRestoreInterrupts(enabled);
        // The retail code restores the two volumes crosswise (right into the left register).
        AISetStreamVolLeft(right);
        AISetStreamVolRight(left);
    } else {
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x1) | state;
    }
}

u32 fn_8017589C(void) {
    return !((__AIRegs[AI_CONTROL] >> 6) & 1);
}

void AISetDSPSampleRate(u32 rate) {
    u8 left, right;
    u32 play, stream_rate;
    BOOL enabled;

    if (rate == fn_8017589C()) {
        return;
    }
    __AIRegs[AI_CONTROL] &= ~0x40;
    if (rate != 0) {
        return;
    }
    left = fn_801759B0();
    right = fn_801759DC();
    play = __AIRegs[AI_CONTROL] & 1;
    stream_rate = fn_80175984();
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    enabled = OSDisableInterrupts();
    __AI_SRC_INIT();
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x2) | (stream_rate << 1);
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x1) | play;
    __AIRegs[AI_CONTROL] |= 0x40;
    OSRestoreInterrupts(enabled);
    AISetStreamVolLeft(left);
    AISetStreamVolRight(right);
}

u32 fn_80175984(void) {
    return (__AIRegs[AI_CONTROL] >> 1) & 1;
}

void AISetStreamVolLeft(u8 vol) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF) | vol;
}

u8 fn_801759B0(void) {
    return __AIRegs[AI_VOLUME] & 0xFF;
}

void AISetStreamVolRight(u8 vol) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF00) | (vol << 8);
}

u8 fn_801759DC(void) {
    return (__AIRegs[AI_VOLUME] >> 8) & 0xFF;
}

static void __AI_set_stream_sample_rate(u32 rate) {
    u8 left, right;
    u32 play, dsp_bit;
    BOOL enabled;

    if (rate == fn_80175984()) {
        return;
    }
    play = __AIRegs[AI_CONTROL] & 1;
    left = fn_801759B0();
    right = fn_801759DC();
    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);
    dsp_bit = __AIRegs[AI_CONTROL] & 0x40;
    __AIRegs[AI_CONTROL] &= ~0x40;
    enabled = OSDisableInterrupts();
    __AI_SRC_INIT();
    __AIRegs[AI_CONTROL] |= dsp_bit;
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x2) | (rate << 1);
    OSRestoreInterrupts(enabled);
    AISetStreamPlayState(play);
    AISetStreamVolLeft(left);
    AISetStreamVolRight(right);
}

void fn_80175B58(void) {
    __AI_init_flag = FALSE;
}

void AIInit(u8* stack) {
    u32 clk, n, k;

    if (__AI_init_flag == TRUE) {
        return;
    }
    OSRegisterVersion(__AIVersion);

    // Sample-timing constants from the OS bus clock (word at 0x800000F8).
    clk = *(u32*)0x800000F8 >> 2;
    n = (u32)((0x431BDE83ull * clk) >> 32) >> 15;
    k = 0x10624DD3;
    __AI_src_tab[0] = (u32)((u64)k * (u32)(n * 0x7B24) >> 32) >> 9;
    __AI_src_tab[1] = (u32)((u64)k * (u32)(n * 0xA428) >> 32) >> 9;
    __AI_src_tab[2] = (u32)((u64)k * (u32)(n * 0xA410) >> 32) >> 9;
    __AI_src_tab[3] = (u32)((u64)k * (u32)(n * 0xF618) >> 32) >> 9;
    __AI_src_tab[4] = (u32)((u64)k * (u32)(n * 0x0BB8) >> 32) >> 9;

    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
    __AIRegs[AI_VOLUME] &= ~0xFF00;
    __AIRegs[AI_VOLUME] &= ~0xFF;
    __AIRegs[AI_INTRPT_TIMING] = 0;
    __AI_set_stream_sample_rate(1);
    AISetDSPSampleRate(0);
    __PADRumbleDisabled = NULL;
    __PADUnknown720 = NULL;
    __AI_stack = stack;
    __OSSetInterruptHandler((__OSInterrupt)5, __AIDHandler);
    __OSUnmaskInterrupts(0x04000000);
    __OSSetInterruptHandler((__OSInterrupt)8, __AISHandler);
    __OSUnmaskInterrupts(0x00800000);
    __AI_init_flag = TRUE;
}

static void __AISHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext ctx;

    (void)interrupt;
    __AIRegs[AI_CONTROL] |= 0x8;
    OSClearContext(&ctx);
    OSSetCurrentContext(&ctx);
    if (__PADUnknown720) {
        __PADUnknown720(__AIRegs[AI_SAMPLE_COUNTER]);
    }
    OSClearContext(&ctx);
    OSSetCurrentContext(context);
}

static void __AIDHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext ctx;

    (void)interrupt;
    __DSPRegs[5] = (__DSPRegs[5] & ~0xA0) | 0x8;
    OSClearContext(&ctx);
    OSSetCurrentContext(&ctx);
    if (__PADRumbleDisabled && !__AI_busy) {
        __AI_busy = TRUE;
        if (__AI_stack) {
            __AICallbackStackSwitch(__PADRumbleDisabled);
        } else {
            __PADRumbleDisabled();
        }
        __AI_busy = FALSE;
    }
    OSClearContext(&ctx);
    OSSetCurrentContext(context);
}

static void __AICallbackStackSwitch(AIDCallback callback) {
    // shortcut: the retail code runs callback on __AI_stack (sp switch, asm only);
    // here it runs on the current stack, upgrade with a native stack-switch helper.
    callback();
}

// Retail __AI_SRC_INIT: waits for sample-counter edges, times two sample periods
// with OSGetTime, then picks one of the stored constants and busy-waits on it.
static void __AI_SRC_INIT(void) {
    u64 t1, t2, delta, span, now, target;
    u32 s;
    BOOL done;

    done = FALSE;
    span = 0;
    t2 = 0;
    while (!done) {
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x20) | 0x20;
        __AIRegs[AI_CONTROL] &= ~0x2;
        __AIRegs[AI_CONTROL] |= 0x1;
        s = __AIRegs[AI_SAMPLE_COUNTER];
        while (__AIRegs[AI_SAMPLE_COUNTER] == s) {
        }
        t1 = OSGetTime();
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~0x2) | 0x2;
        __AIRegs[AI_CONTROL] |= 0x1;
        s = __AIRegs[AI_SAMPLE_COUNTER];
        while (__AIRegs[AI_SAMPLE_COUNTER] == s) {
        }
        t2 = OSGetTime();
        delta = t2 - t1;
        __AIRegs[AI_CONTROL] &= ~0x3;

        if ((s64)(delta - (__AI_src_tab[0] - __AI_src_tab[4])) < 0) {
            span = __AI_src_tab[2];
            done = TRUE;
        } else if ((s64)(delta - (__AI_src_tab[0] + __AI_src_tab[4])) < 0) {
            done = FALSE;
        } else if ((s64)(delta - (__AI_src_tab[1] - __AI_src_tab[4])) < 0) {
            span = __AI_src_tab[3];
            done = TRUE;
        } else {
            done = FALSE;
        }
    }
    target = t2 + span;
    do {
        now = OSGetTime();
    } while ((s64)now < (s64)target);
}

#ifdef __cplusplus
}
#endif
