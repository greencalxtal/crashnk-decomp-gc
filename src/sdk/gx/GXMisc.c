// Dolphin SDK: GXMisc (partial carve).
// Source: doldecomp/dolsdk2001 src/gx/GXMisc.c (__GXPEInit, CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): this carve covers
//     GXFinishInterruptHandler and __GXPEInit (0x8018EFE8..0x8018F0EC);
//     the earlier GXMisc functions are not yet carved.
//     GXTokenInterruptHandler and the static FinishQueue, DrawDoneCB
//     and DrawDone are defined in that earlier part, so they are
//     declared (not static) here; their .sbss storage stays with the
//     auto fragment that the earlier GXMisc functions reference it
//     from (TokenCB 0x80297998, DrawDoneCB 0x8029799C, DrawDone
//     0x802979A0, FinishQueue 0x802979A4 in the 2001 source order).
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: __GXPEInit is byte-identical to the 2001 SDK object
//     (docs/sdk_confirmations.txt), and GXFinishInterruptHandler
//     matches the 2001 SDK source at the same size (132 B).
// Data: none of its own in this carve.
//
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern GXDrawDoneCallback DrawDoneCB;
extern u8 DrawDone;
extern OSThreadQueue FinishQueue;

void GXFinishInterruptHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 3, 1);
    GX_SET_PE_REG(5, reg);
    DrawDone = 1;
    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&FinishQueue);
}

void __GXPEInit(void) {
    u32 reg;

    __OSSetInterruptHandler(0x12, GXTokenInterruptHandler);
    __OSSetInterruptHandler(0x13, GXFinishInterruptHandler);
    OSInitThreadQueue(&FinishQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(0, reg, 1, 2, 1);
    SET_REG_FIELD(0, reg, 1, 3, 1);
    SET_REG_FIELD(0, reg, 1, 0, 1);
    SET_REG_FIELD(0, reg, 1, 1, 1);
    GX_SET_PE_REG(5, reg);
}
