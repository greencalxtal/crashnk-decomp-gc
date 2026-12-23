// Dolphin SDK: SI steering wheel support (SISteering), written from the retail asm.
// .text 0x80086020..0x800867A4, .bss 0x802391D0 (per-channel table, 4 x 0x28),
// .sbss 0x802975B0..0x802975C0 (sSteerLock, sSteerPollCb, sSteerMask).
//
// No upstream source is transferred here: the functions are written from the
// retail asm, and the field offsets come from it (stride 0x28 per channel).

#include <dolphin/os.h>
#include <dolphin/sipriv.h>

// Retail functions referenced from this unit (no header declares them).
extern "C" void fn_8008601C(void);
extern "C" void __OSReschedule(void);
extern "C" void fn_800E421C(void* self, s32 value);
extern "C" void fn_800E4238(void* self, f32 value);

typedef void (*SteerOneShot)(s32 chan);
typedef void (*SteerCb)(s32 chan, s32 status);
typedef void (*SteerPollCb)(void);

typedef struct SteerChan {
    u8 cmd;            // 0x00: SI output byte (0xFF requests the reset)
    u8 pad01[2];
    u8 rsp[9];         // 0x03: SI input buffer
    u32 outBytes;      // 0x0C
    u32 inBytes;       // 0x10
    SteerCb cb14;      // 0x14: user callback, cleared before it runs
    s32 status;        // 0x18
    u8 pad1C[8];
    SteerOneShot cb24; // 0x24: one-shot continuation, cleared before it runs
} SteerChan;

typedef struct SteeringPacket {
    u16 x;             // 0
    u8 y;              // 2
    s8 z;              // 3
    u8 a4;
    u8 a5;
    u8 a6;
    u8 a7;
    s8 err;            // 8: copy of the channel status
} SteeringPacket;

typedef struct SteeringTuning {
    u8 pad00[0xC];
    s32 f0C;
    f32 f10;
} SteeringTuning;

static SteerChan sSteer[4];        // lbl_802391D0
static u32 sSteerLock[2];          // lbl_802975B0 (only the first word is read)
static SteerPollCb sSteerPollCb;   // lbl_802975B8
static u32 sSteerMask;             // lbl_802975BC

extern "C" void __SISteeringEnable(s32 chan);
extern "C" void __SISteeringTransfer(s32 chan, u32 outBytes, u32 inBytes, SteerOneShot cb);
extern "C" void TypeAndStatusCallback(s32 chan, u32 type);
extern "C" void __SISteeringHandler(s32 chan, u32 sr, OSContext* context);

extern "C" void ResetProc(s32 chan)
{
    SteerChan* s = &sSteer[chan];
    if (s->status == 0 && sSteerLock[0] == 0) {
        __SISteeringEnable(chan);
    }
}

extern "C" s32 SIResetSteeringAsync(s32 chan, SteerCb cb)
{
    SteerChan* s = &sSteer[chan];
    s32 ret;
    if (cb == 0) {
        cb = (SteerCb)fn_8008601C;
    }
    BOOL level = OSDisableInterrupts();
    if (s->cb14 != 0) {
        ret = -2;
    } else {
        s->cb14 = cb;
        ret = 0;
    }
    OSRestoreInterrupts(level);
    if (ret != 0) {
        return ret;
    }
    s->cmd = 0xFF;
    __SISteeringTransfer(chan, 1, 3, ResetProc);
    return 0;
}

extern "C" void __SISteeringHandler(s32 chan, u32 sr, OSContext* context)
{
    SteerChan* s = &sSteer[chan];
    OSContext ctx;

    if (sSteerLock[0] != 0) {
        return;
    }
    if (sr & 0x8) {
        s->status = -1;
    } else if (sr & 0x7) {
        s->status = -3;
    } else {
        s->status = 0;
    }
    if (s->cb24 != 0) {
        SteerOneShot f = s->cb24;
        s->cb24 = 0;
        f(chan);
    }
    if (s->cb14 != 0) {
        OSClearContext(&ctx);
        OSSetCurrentContext(&ctx);
        SteerCb f = s->cb14;
        s->cb14 = 0;
        f(chan, s->status);
        OSClearContext(&ctx);
        OSSetCurrentContext(context);
    }
}

extern "C" void TypeAndStatusCallback(s32 chan, u32 type)
{
    SteerChan* s = &sSteer[chan];

    if (sSteerLock[0] != 0) {
        return;
    }
    if ((type & 0xFFFF0000) == 0x80000000) {
        if (SITransfer(chan, s, s->outBytes, s->rsp, s->inBytes, __SISteeringHandler, 0)) {
            return;
        }
        s->status = -2;
    } else {
        s->status = -1;
    }
    if (s->cb24 != 0) {
        SteerOneShot f = s->cb24;
        s->cb24 = 0;
        f(chan);
    }
    if (s->cb14 != 0) {
        OSContext* saved = OSGetCurrentContext();
        OSContext ctx;
        OSClearContext(&ctx);
        OSSetCurrentContext(&ctx);
        SteerCb f = s->cb14;
        s->cb14 = 0;
        f(chan, s->status);
        OSClearContext(&ctx);
        OSSetCurrentContext(saved);
        __OSReschedule();
    }
}

extern "C" void __SISteeringTransfer(s32 chan, u32 outBytes, u32 inBytes, SteerOneShot cb)
{
    SteerChan* s = &sSteer[chan];
    BOOL level = OSDisableInterrupts();
    s->cb24 = cb;
    s->outBytes = outBytes;
    s->inBytes = inBytes;
    SIGetTypeAsync(chan, TypeAndStatusCallback);
    OSRestoreInterrupts(level);
}

extern "C" void __SISteeringEnable(s32 chan)
{
    u32 mask = 0x80000000 >> chan;
    u32 resp[2];

    if (!(sSteerMask & mask)) {
        sSteerMask |= mask;
        SIGetResponse(chan, resp);
        SISetCommand(chan, 0x300680);
        SIEnablePolling(sSteerMask);
    }
}

extern "C" s32 SIReadSteering(s32 chan, SteeringPacket* out)
{
    SteerChan* s = &sSteer[chan];
    u32 mask = 0x80000000 >> chan;
    u32 resp[2];

    BOOL level = OSDisableInterrupts();
    if (SIIsChanBusy(chan)) {
        s->status = -2;
    } else if (!(sSteerMask & mask)) {
        s->status = -1;
    } else if (SIGetStatus(chan) & 0x8) {
        SIGetResponse(chan, resp);
        SIDisablePolling(mask);
        sSteerMask &= ~mask;
        s->status = -1;
    } else if (!SIGetResponse(chan, resp) || (resp[0] & 0x80000000)) {
        s->status = -3;
    } else {
        s->status = 0;
        if (out != 0) {
            out->x = (u16)(resp[0] >> 16);
            out->y = (u8)((resp[0] >> 8) & 0xFF);
            out->z = (s8)((resp[0] & 0xFF) - 0x80);
            out->a4 = (u8)(resp[1] >> 24);
            out->a5 = (u8)((resp[1] >> 16) & 0xFF);
            out->a6 = (u8)((resp[1] >> 8) & 0xFF);
            out->a7 = (u8)(resp[1] & 0xFF);
        }
    }
    if (out != 0) {
        out->err = (s8)s->status;
    }
    OSRestoreInterrupts(level);
    return s->status;
}

extern "C" void fn_80086574(__OSInterrupt irq, OSContext* context)
{
    OSContext ctx;
    if (sSteerPollCb != 0) {
        OSClearContext(&ctx);
        OSSetCurrentContext(&ctx);
        sSteerPollCb();
        OSClearContext(&ctx);
        OSSetCurrentContext(context);
    }
}

extern "C" SteerPollCb fn_800865D4(SteerPollCb cb)
{
    SteerPollCb old = sSteerPollCb;
    sSteerPollCb = cb;
    if (cb != 0) {
        SIRegisterPollingHandler(fn_80086574);
    } else {
        SIUnregisterPollingHandler(fn_80086574);
    }
    return old;
}

extern "C" void SIControlSteering(s32 chan, u32 flags, s32 value)
{
    u32 v;
    if (value > -0x80) {
        v = (value < 0x80) ? (u32)(value + 0x80) : 0x100;
    } else {
        v = 0;
    }
    v = (v | (flags & 0x600)) & 0x7FF;
    BOOL level = OSDisableInterrupts();
    if (sSteerMask & (0x80000000 >> chan)) {
        v |= 0x300000;
        SISetCommand(chan, v);
        SITransferCommands();
    }
    OSRestoreInterrupts(level);
}

extern "C" void fn_800866C8(SteeringTuning* t, void* obj)
{
    fn_800E421C(obj, t->f0C);
    fn_800E4238(obj, t->f10);
}

extern "C" void fn_80086714(SteeringTuning* t, void* obj)
{
    s32 v = ((s32 (*)(void*))(*(void (**)())((u8*)*(void**)obj + 0x360)))(obj);
    ((void (*)(void*, s32))(*(void (**)())((u8*)*(void**)t + 0x74)))(t, v);
    ((void (*)(void*))(*(void (**)())((u8*)*(void**)obj + 0x368)))(obj);
    ((void (*)(void*))(*(void (**)())((u8*)*(void**)t + 0x78)))(t);
}

extern "C" void fn_8008679C(SteeringTuning* t, f32 value)
{
    t->f10 = value;
}
