// Dolphin SDK: GXBump (partial carve).
// Source: doldecomp/dolsdk2004 src/gx/GXBump.c (CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): only __GXFlushTextureState
//     is in this carve (0x80191D70..0x80191D94, the last function of
//     GXBump.c in this drop); the earlier GXBump functions are not
//     yet carved.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: __GXFlushTextureState is byte-identical to the 2004 SDK
//     object (docs/sdk_confirmations.txt).
// Data: none of its own in this carve.
//

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void __GXFlushTextureState(void) {
    GX_WRITE_RAS_REG(gx->bpMask);
    gx->bpSentNot = 0;
}
