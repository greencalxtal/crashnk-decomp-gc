// sdk unit .text 0x80193C3C-0x80194FD4
// AXFX high-quality reverb for Dolby Pro Logic II (4 channels), with its
// allocator hooks, followed by the ARAM paging half of the virtual memory
// library (init, page fault handler, page store).

#include <dolphin/os.h>

extern "C" {

typedef void* (*AllocFn)(u32 size);
typedef void (*FreeFn)(void* ptr);
typedef void (*SwapCallback)(u32 addr, u32 frame, u32 index, u32 usec, u32 wrote);

// inPoint, outPoint and length are byte offsets into inputs.
typedef struct {
    s32 inPoint;
    s32 outPoint;
    s32 length;
    f32* inputs;
    f32 lastOutput;
} DelayLine;

typedef struct {
    DelayLine AP[12];       // 0x000, 3 per channel
    DelayLine C[12];        // 0x0F0, 3 per channel
    f32 allPassCoeff;       // 0x1E0
    f32 combCoef[12];       // 0x1E4
    f32 lpLastout[4];       // 0x214
    f32 level;              // 0x224
    f32 damping;            // 0x228
    s32 preDelayTime;       // 0x22C
    u32 unk230;
    f32* preDelayLine[4];   // 0x234
    f32* preDelayPtr[4];    // 0x244
    u8 tempDisableFX;       // 0x254
    f32 coloration;         // 0x258
    f32 mix;                // 0x25C
    f32 time;               // 0x260
    f32 dampingParam;       // 0x264
    f32 preDelay;           // 0x268
} ReverbHiDpl2;

extern volatile OSHeapHandle __OSCurrHeap;
extern AllocFn lbl_802974F8;
extern FreeFn lbl_802974FC;
extern s32 lbl_8022CD88[];  // delay lengths: 3 comb, 2 shared all-pass, 4 per-channel all-pass

extern u32 lbl_80297500;
extern u32 lbl_802979B8;
extern u32 lbl_802979BC;
extern u32 lbl_802979C0;
extern u32 lbl_802979C4;
extern SwapCallback lbl_802979C8;
extern s32 lbl_802979CC;

float fn_800822F8(double x, double y);
void fn_8019587C(void (*callback)(u32 addr));
void fn_80195948(void);
void fn_801957DC(void);
void fn_801959A0(u32 addr, u32 phys, u32 index);
void fn_80195A0C(u32 addr, u32 index);
u32 fn_80195AC8(u32 addr);
u32 fn_80195B50(u32 addr);
u32 fn_80195B7C(u32 index);
void fn_8019502C(s32 a);
void fn_80195034(s32 a);
void fn_8019503C(s32 a);
u32 fn_80195044(void);
u32 fn_80195670(u32 addr);
u32 fn_801956B0(u32 addr);
void fn_801956D0(u32 addr);
void fn_80195708(u32 addr);
u32 fn_80195720(u32 addr);
void fn_80195734(void);
u32 ARGetDMAStatus(void);
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length);
u16 __ARGetInterruptStatus(void);
void __ARClearInterrupt(void);
void DCFlushRange(void* addr, u32 nBytes);
void ICInvalidateRange(void* addr, u32 nBytes);
void* memset(void*, int, unsigned long);

void fn_80194CF4(void);
u32 fn_80194CD4(void);
void fn_80194D24(u32 addr);

void* fn_80193C3C(u32 size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

void fn_80193C64(void* ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

void fn_80193C8C(AllocFn alloc, FreeFn free) {
    lbl_802974F8 = alloc;
    lbl_802974FC = free;
}

static void SetDelay(DelayLine* dl, s32 lag) {
    dl->outPoint = dl->inPoint - lag * 4;
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

static void CreateDelay(DelayLine* dl, s32 len) {
    s32 n = len + 2;

    dl->length = n * 4;
    dl->inputs = (f32*)lbl_802974F8(n * 4);
    memset(dl->inputs, 0, n * 4);
    dl->lastOutput = 0.0f;
    SetDelay(dl, n >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
}

s32 fn_80193C98(ReverbHiDpl2* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 preDelay) {
    u8 i;
    u8 j;
    u8 k;

    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f ||
        mix > 1.0f || damping < 0.0f || damping > 1.0f || preDelay < 0.0f || preDelay > 0.1f) {
        return 0;
    }

    memset(rv, 0, 0x254);
    time *= 32000.0f;

    for (k = 0; k < 4; k++) {
        for (i = 0; i < 3; i++) {
            CreateDelay(&rv->C[k * 3 + i], lbl_8022CD88[i]);
            SetDelay(&rv->C[k * 3 + i], lbl_8022CD88[i]);
            rv->combCoef[k * 3 + i] = fn_800822F8(10.0f, (f32)(lbl_8022CD88[i] * -3) / time);
        }
        for (j = 0; j < 2; j++) {
            CreateDelay(&rv->AP[k * 3 + j], lbl_8022CD88[3 + j]);
            SetDelay(&rv->AP[k * 3 + j], lbl_8022CD88[3 + j]);
        }
        CreateDelay(&rv->AP[k * 3 + 2], lbl_8022CD88[5 + k]);
        SetDelay(&rv->AP[k * 3 + 2], lbl_8022CD88[5 + k]);
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);

    if (preDelay != 0.0f) {
        rv->preDelayTime = (s32)(32000.0f * preDelay);
        for (i = 0; i < 4; i++) {
            rv->preDelayLine[i] = (f32*)lbl_802974F8(rv->preDelayTime * 4);
            memset(rv->preDelayLine[i], 0, rv->preDelayTime * 4);
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 4; i++) {
            rv->preDelayPtr[i] = 0;
            rv->preDelayLine[i] = 0;
        }
    }
    return 1;
}

s32 ReverbHIModifyDpl2(ReverbHiDpl2* rv, f32 coloration, f32 time, f32 mix, f32 damping,
                       f32 preDelay) {
    u8 i;

    // Retail checks preDelay against 100 here, against 0.1 in fn_80193C98.
    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f ||
        mix > 1.0f || damping < 0.0f || damping > 1.0f || preDelay < 0.0f || preDelay > 100.0f) {
        return 0;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (0.05f + 0.8f * rv->damping);

    for (i = 0; i < 12; i++) {
        lbl_802974FC(rv->AP[i].inputs);
    }
    for (i = 0; i < 12; i++) {
        lbl_802974FC(rv->C[i].inputs);
    }
    if (rv->preDelayTime != 0) {
        for (i = 0; i < 4; i++) {
            lbl_802974FC(rv->preDelayLine[i]);
        }
    }
    return fn_80193C98(rv, coloration, time, mix, damping, preDelay);
}

#define ADVANCE(point, len) \
    do {                    \
        point += 4;         \
        if (point == len) { \
            point = 0;      \
        }                   \
    } while (0)
#define AT(line, point) (*(f32*)((u8*)(line)->inputs + (point)))

// Retail is hand-written asm using fused multiply-add.
#pragma fp_contract on
// Runs one 160-sample channel in place: pre-delay, 3 parallel combs, 2 all-pass,
// low-pass, 1 all-pass.
void HandleReverbDpl2(s32* sptr, ReverbHiDpl2* rv, s32 k) {
    DelayLine* c = &rv->C[k * 3];
    DelayLine* ap = &rv->AP[k * 3];
    f32 allPassCoeff = rv->allPassCoeff;
    f32 damping = rv->damping;
    f32 wet = rv->level * 0.6f;
    f32 dry = 0.6f - wet;
    f32 coef0 = rv->combCoef[k * 3];
    f32 coef1 = rv->combCoef[k * 3 + 1];
    f32 coef2 = rv->combCoef[k * 3 + 2];
    f32 lpLast = rv->lpLastout[k];
    s32 preDelayTime = rv->preDelayTime;
    f32 last0 = c[0].lastOutput;
    f32 last1 = c[1].lastOutput;
    f32 last2 = c[2].lastOutput;
    f32 apLast0 = ap[0].lastOutput;
    f32 apLast1 = ap[1].lastOutput;
    f32 apLast2 = ap[2].lastOutput;
    s32 i;

    for (i = 0; i < 160; i++) {
        f32 sample = (f32)sptr[i];
        f32 input = sample;
        f32 x;
        f32 y;

        if (preDelayTime != 0) {
            f32* line = rv->preDelayLine[k];
            f32* p = rv->preDelayPtr[k];
            f32* last = line + (preDelayTime - 1);

            p++;
            input = p[-1];
            p[-1] = sample;
            if (p == last) {
                p = line;
            }
            // Retail stores through the line pointer instead of rv, so
            // preDelayPtr[k] never advances.
            *(f32**)((u8*)line + 0x244) = p;
        }

        AT(&c[0], c[0].inPoint) = coef0 * last0 + input;
        AT(&c[1], c[1].inPoint) = coef1 * last1 + input;
        ADVANCE(c[0].inPoint, c[0].length);
        ADVANCE(c[1].inPoint, c[1].length);
        last0 = AT(&c[0], c[0].outPoint);
        last1 = AT(&c[1], c[1].outPoint);
        ADVANCE(c[0].outPoint, c[0].length);
        ADVANCE(c[1].outPoint, c[1].length);
        x = last0 + last1;
        AT(&c[2], c[2].inPoint) = coef2 * last2 + input;
        ADVANCE(c[2].inPoint, c[2].length);
        last2 = AT(&c[2], c[2].outPoint);
        ADVANCE(c[2].outPoint, c[2].length);
        x += last2;

        y = allPassCoeff * apLast0 + x;
        AT(&ap[0], ap[0].inPoint) = y;
        x = apLast0 - allPassCoeff * y;
        ADVANCE(ap[0].inPoint, ap[0].length);
        apLast0 = AT(&ap[0], ap[0].outPoint);
        ADVANCE(ap[0].outPoint, ap[0].length);

        y = allPassCoeff * apLast1 + x;
        AT(&ap[1], ap[1].inPoint) = y;
        x = apLast1 - allPassCoeff * y;
        ADVANCE(ap[1].inPoint, ap[1].length);
        apLast1 = AT(&ap[1], ap[1].outPoint);
        ADVANCE(ap[1].outPoint, ap[1].length);

        lpLast = damping * lpLast + x * 0.3f;

        y = allPassCoeff * apLast2 + lpLast;
        AT(&ap[2], ap[2].inPoint) = y;
        x = apLast2 - allPassCoeff * y;
        apLast2 = AT(&ap[2], ap[2].outPoint);
        ADVANCE(ap[2].inPoint, ap[2].length);
        ADVANCE(ap[2].outPoint, ap[2].length);

        sptr[i] = (s32)(wet * x + dry * sample);
    }

    c[0].lastOutput = last0;
    c[1].lastOutput = last1;
    c[2].lastOutput = last2;
    ap[0].lastOutput = apLast0;
    ap[1].lastOutput = apLast1;
    ap[2].lastOutput = apLast2;
    rv->lpLastout[k] = lpLast;
}

#pragma fp_contract reset

s32 AXFXReverbHiInitDpl2(ReverbHiDpl2* rv) {
    s32 level = OSDisableInterrupts();
    s32 result;

    rv->tempDisableFX = 0;
    result = fn_80193C98(rv, rv->coloration, rv->time, rv->mix, rv->dampingParam, rv->preDelay);
    OSRestoreInterrupts(level);
    return result;
}

s32 fn_801948CC(ReverbHiDpl2* rv) {
    s32 level = OSDisableInterrupts();

    lbl_802974FC(rv->AP[0].inputs);
    lbl_802974FC(rv->AP[1].inputs);
    lbl_802974FC(rv->AP[2].inputs);
    lbl_802974FC(rv->AP[3].inputs);
    lbl_802974FC(rv->AP[4].inputs);
    lbl_802974FC(rv->AP[5].inputs);
    lbl_802974FC(rv->AP[6].inputs);
    lbl_802974FC(rv->AP[7].inputs);
    lbl_802974FC(rv->AP[8].inputs);
    lbl_802974FC(rv->AP[9].inputs);
    lbl_802974FC(rv->AP[10].inputs);
    lbl_802974FC(rv->AP[11].inputs);
    lbl_802974FC(rv->C[0].inputs);
    lbl_802974FC(rv->C[1].inputs);
    lbl_802974FC(rv->C[2].inputs);
    lbl_802974FC(rv->C[3].inputs);
    lbl_802974FC(rv->C[4].inputs);
    lbl_802974FC(rv->C[5].inputs);
    lbl_802974FC(rv->C[6].inputs);
    lbl_802974FC(rv->C[7].inputs);
    lbl_802974FC(rv->C[8].inputs);
    lbl_802974FC(rv->C[9].inputs);
    lbl_802974FC(rv->C[10].inputs);
    lbl_802974FC(rv->C[11].inputs);
    if (rv->preDelayTime != 0) {
        lbl_802974FC(rv->preDelayLine[0]);
        lbl_802974FC(rv->preDelayLine[1]);
        lbl_802974FC(rv->preDelayLine[2]);
        lbl_802974FC(rv->preDelayLine[3]);
    }
    OSRestoreInterrupts(level);
    return 1;
}

s32 fn_80194AE0(ReverbHiDpl2* rv) {
    s32 level = OSDisableInterrupts();

    rv->tempDisableFX = 1;
    ReverbHIModifyDpl2(rv, rv->coloration, rv->time, rv->mix, rv->dampingParam, rv->preDelay);
    rv->tempDisableFX = 0;
    OSRestoreInterrupts(level);
    return 1;
}

void AXFXReverbHiCallbackDpl2(s32** buffers, ReverbHiDpl2* rv) {
    if (rv->tempDisableFX == 0) {
        HandleReverbDpl2(buffers[0], rv, 0);
        HandleReverbDpl2(buffers[1], rv, 1);
        HandleReverbDpl2(buffers[2], rv, 2);
        HandleReverbDpl2(buffers[3], rv, 3);
    }
}

void fn_80194BD0(u32 size, u32 reserved, u32 aramSize) {
    s32 level;

    if (lbl_802979CC == 0) {
        level = OSDisableInterrupts();
        lbl_802979CC = 1;
        lbl_80297500 = reserved;
        lbl_802979C0 = aramSize;
        lbl_802979B8 = size;
        lbl_802979C4 = size >> 12;
        fn_8019587C(fn_80194D24);
        fn_80195734();
        fn_801957DC();
        fn_80194CF4();
        OSRestoreInterrupts(level);
    }
}

void fn_80194C6C(void) {
    if (lbl_802979CC == 1) {
        fn_80195948();
        fn_8019503C(1);
        fn_80195034(0);
        fn_8019502C(1);
        lbl_802979B8 = 0;
        lbl_802979BC = 0;
        lbl_802979C0 = 0;
        lbl_80297500 = 0x4000;
        lbl_802979C4 = 0;
        lbl_802979C8 = 0;
        lbl_802979CC = 0;
    }
}

u32 fn_80194CD4(void) {
    return lbl_802979C4;
}

u32 fn_80194CDC(void) {
    return lbl_802979C0;
}

u32 fn_80194CE4(void) {
    return lbl_80297500;
}

u32 fn_80194CEC(void) {
    return lbl_802979BC;
}

void fn_80194CF4(void) {
    lbl_802979BC = (u32)OSGetArenaLo();
    OSSetArenaLo((void*)(lbl_802979BC + lbl_802979B8));
}

// Page fault handler: picks a frame, writes its old page to ARAM if dirty and
// loads the faulting page.
void fn_80194D24(u32 addr) {
    u32 start = (u32)OSTicksToMicroseconds(OSGetTime());
    u32 page = addr & ~0xFFF;
    u32 wrote = 0;
    u32 index = fn_80195044();
    u32 frame = lbl_802979BC + (index << 12);
    u32 old = fn_80195B7C(index);
    s32 level = OSDisableInterrupts();
    s32 pending;

    while (ARGetDMAStatus() != 0) {}
    pending = __ARGetInterruptStatus();

    if (old != 0) {
        if (fn_80195AC8(old)) {
            fn_80195708(old);
            DCFlushRange((void*)frame, 0x1000);
            wrote = 1;
            ARStartDMA(0, frame, fn_80195670(old), 0x1000);
            while (ARGetDMAStatus() != 0) {}
        }
        fn_80195A0C(old, index);
    }

    if (fn_80195720(page)) {
        ARStartDMA(1, frame, fn_80195670(page), 0x1000);
        while (ARGetDMAStatus() != 0) {}
        DCInvalidateRange((void*)frame, 0x1000);
        ICInvalidateRange((void*)frame, 0x1000);
    } else if (!fn_801956B0(page)) {
        fn_801956D0(page);
    }

    if (pending == 0) {
        __ARClearInterrupt();
    }
    fn_801959A0(page, frame, index);
    OSRestoreInterrupts(level);

    if (lbl_802979C8 != 0) {
        u32 end = (u32)OSTicksToMicroseconds(OSGetTime());

        lbl_802979C8(addr, frame, index, end - start, wrote);
    }
}

void fn_80194F20(u32 addr) {
    u32 frame = fn_80195B50(addr);
    s32 level = OSDisableInterrupts();
    s32 pending;

    while (ARGetDMAStatus() != 0) {}
    pending = __ARGetInterruptStatus();
    DCFlushRange((void*)frame, 0x1000);
    ARStartDMA(0, frame, fn_80195670(addr), 0x1000);
    while (ARGetDMAStatus() != 0) {}
    if (pending == 0) {
        __ARClearInterrupt();
    }
    OSRestoreInterrupts(level);
    fn_80195708(addr);
}

}
