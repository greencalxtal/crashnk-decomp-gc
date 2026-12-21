// Dolphin SDK: AXOut.
// Source: doldecomp/dolsdk2001 src/ax/AXOut.c (CC0), the revision closest to
// this drop: __AXOutInit takes no argument, AXRegisterCallback returns void,
// and the DSP task is a plain global. The buffer-mode and DEBUG-only parts of
// doldecomp/dolsdk2004 src/ax/AXOut.c are not in this image.
//
// Adapted for Crash Nitro Kart (GCNE7D): __AXOutInitDSP and the callbacks keep
// the retail store order; __AXDebugSteppingMode is kept (set to 0 in
// __AXOutInit, never read).
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Data: .bss 0x80247980..0x8024C1A0, .sbss 0x80297800..0x80297820.
//
#include <dolphin/ai.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/ax.h>

#include <dolphin/__ax.h>

/* Clears 80 consecutive u32 words starting at p[0]; used to unroll the
 * buffer-clear loops in __AXOutInit. */
#define AX_ZERO8(p, o)                                                         \
    (p)[(o) + 0] = 0; (p)[(o) + 1] = 0; (p)[(o) + 2] = 0; (p)[(o) + 3] = 0;   \
    (p)[(o) + 4] = 0; (p)[(o) + 5] = 0; (p)[(o) + 6] = 0; (p)[(o) + 7] = 0;
#define AX_ZERO80(p)                                                           \
    AX_ZERO8(p, 0)  AX_ZERO8(p, 8)  AX_ZERO8(p, 16) AX_ZERO8(p, 24)           \
    AX_ZERO8(p, 32) AX_ZERO8(p, 40) AX_ZERO8(p, 48) AX_ZERO8(p, 56)           \
    AX_ZERO8(p, 64) AX_ZERO8(p, 72)

static s16 __AXOutBuffer[2][320];
static s32 __AXOutSBuffer[160];
AXPROFILE __AXLocalProfile;
DSPTaskInfo __AXDSPTask;
u16 __AXDramImage[8192];

static volatile u32 __AXOutFrame;
static volatile u32 __AXOutDspReady;
static volatile OSTime __AXOsTime;
static void (*__AXUserFrameCallback)(void);
static volatile int __AXDSPInitFlag;
static volatile int __AXDSPDoneFlag;
static volatile u32 __AXDebugSteppingMode;

void __AXOutNewFrame(u32 lessDspCycles) {
    u32 cl;
    AXPROFILE* profile;
    u8* src;
    u8* dest;
    u32 i;

    __AXLocalProfile.axFrameStart = OSGetTime();
    __AXSyncPBs(lessDspCycles);
    __AXPrintStudio();
    cl = __AXGetCommandListAddress();

    DSPSendMailToDSP(0xBABE0180);
    do {
    } while (DSPCheckMailToDSP() != 0);

    DSPSendMailToDSP(cl);
    do {
    } while (DSPCheckMailToDSP() != 0);

    __AXServiceCallbackStack();
    __AXLocalProfile.auxProcessingStart = OSGetTime();
    __AXProcessAux();
    __AXLocalProfile.auxProcessingEnd = OSGetTime();
    __AXLocalProfile.userCallbackStart = OSGetTime();

    if (__AXUserFrameCallback) {
        __AXUserFrameCallback();
    }

    __AXLocalProfile.userCallbackEnd = OSGetTime();
    __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[__AXOutFrame][0]);
    __AXOutFrame += 1;
    __AXOutFrame &= 1;
    AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], sizeof(__AXOutBuffer[0]));

    __AXLocalProfile.axFrameEnd = OSGetTime();
    __AXLocalProfile.axNumVoices = __AXGetNumVoices();
    profile = __AXGetCurrentProfile();

    if (profile) {
        i = sizeof(AXPROFILE);
        dest = (u8*)profile;
        src = (u8*)&__AXLocalProfile;

        while (i != 0) {
            *dest = *src;
            dest++;
            src++;
            i--;
        }
    }
}

void __AXOutAiCallback(void) {
    if (__AXOutDspReady == 0) {
        __AXOsTime = OSGetTime();
    }

    if (__AXOutDspReady == 1) {
        __AXOutDspReady = 0;
        __AXOutNewFrame(0);
    } else {
        __AXOutDspReady = 2;
        DSPAssertTask(&__AXDSPTask);
    }
}

static void __AXDSPInitCallback(void* task) {
    __AXDSPInitFlag = 1;
}

static void __AXDSPResumeCallback(void* task) {
    if (__AXOutDspReady == 2) {
        __AXOutDspReady = 0;
        __AXOutNewFrame((u32)(OSGetTime() - __AXOsTime) / 4);
        return;
    }

    __AXOutDspReady = 1;
}

static void __AXDSPDoneCallback(void* task) {
    __AXDSPDoneFlag = 1;
}

void __AXOutInitDSP(void) {
    __AXDSPTask.iram_mmem_addr = axDspSlave;
    __AXDSPTask.iram_length = axDspSlaveLength;
    __AXDSPTask.iram_addr = 0;

    __AXDSPTask.dram_mmem_addr = __AXDramImage;
    __AXDSPTask.dram_length = 0x2000;
    __AXDSPTask.dram_addr = 0;

    __AXDSPTask.dsp_init_vector = 0x10;
    __AXDSPTask.dsp_resume_vector = 0x30;

    __AXDSPTask.init_cb = __AXDSPInitCallback;
    __AXDSPTask.res_cb = __AXDSPResumeCallback;
    __AXDSPTask.done_cb = __AXDSPDoneCallback;
    __AXDSPTask.req_cb = NULL;

    __AXDSPTask.priority = 0;

    __AXDSPInitFlag = 0;
    __AXDSPDoneFlag = 0;

    if (DSPCheckInit() == 0) {
        DSPInit();
    }

    DSPAddTask(&__AXDSPTask);
    do {
    } while (__AXDSPInitFlag == 0);
}

void __AXOutInit(void) {
    __AXOutFrame = 0;
    __AXDebugSteppingMode = 0;

    {
        u32* p = (u32*)__AXOutBuffer;
        int i;

        for (i = 0; i < 4; i++) {
            AX_ZERO80(p);
            p += 80;
        }
    }
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));

    {
        u32* p = (u32*)__AXOutSBuffer;
        int i;

        for (i = 0; i < 2; i++) {
            AX_ZERO80(p);
            p += 80;
        }
    }
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));

    __AXOutInitDSP();
    AIRegisterDMACallback(__AXOutAiCallback);

    __AXNextFrame(__AXOutSBuffer, &__AXOutBuffer[1][0]);

    __AXOutDspReady = 1;
    __AXUserFrameCallback = NULL;

    AIInitDMA((u32)&__AXOutBuffer[__AXOutFrame][0], sizeof(__AXOutBuffer[0]));
    AIStartDMA();
}

void __AXOutQuit(void) {
    BOOL old;

    old = OSDisableInterrupts();
    __AXUserFrameCallback = NULL;
    AIStopDMA();
    DSPHalt();
    do {
    } while (DSPGetDMAStatus() != 0);
    DSPReset();
    OSRestoreInterrupts(old);
}

void AXRegisterCallback(AXCallback callback) {
    __AXUserFrameCallback = callback;
}
