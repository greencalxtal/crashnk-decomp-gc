// Dolphin SDK: GXMisc (partial carve).
// Source: doldecomp/dolsdk2001 src/gx/GXMisc.c (__GXPEInit, CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): only __GXPEInit is in this
//     carve (0x8018F06C..0x8018F0EC); the earlier GXMisc functions and
//     the TokenCB/DrawDoneCB/DrawDone statics are not yet carved.
//     GXTokenInterruptHandler and the static FinishQueue are defined
//     in that earlier part, so they are declared (not static) here;
//     FinishQueue's .sbss storage stays with the auto fragment that
//     the earlier GXMisc functions reference it from.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: __GXPEInit is byte-identical to the 2001 SDK object
//     (docs/sdk_confirmations.txt).
// Data: none of its own in this carve.
//
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern OSThreadQueue FinishQueue;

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
