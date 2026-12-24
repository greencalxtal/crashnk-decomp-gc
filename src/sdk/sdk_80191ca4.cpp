// Dolphin SDK: __GXUpdateBPMask (GXBump), carve 0x80191CA4..0x80191D70.
// Source: doldecomp/dolsdk2004 src/gx/GXBump.c.
// As in the SDK, map is only assigned for stages 0..3.

#include <dolphin/gx.h>
extern "C" {
#include <dolphin/gx/__gx.h>
}

extern "C" void __GXUpdateBPMask(void) {
    u32 nIndStages;
    u32 i;
    u32 map;
    u32 new_imask;

    new_imask = 0;
    nIndStages = GET_REG_FIELD(gx->genMode, 3, 16);
    for (i = 0; i < nIndStages; i++) {
        switch (i) {
        case 0:
            map = GET_REG_FIELD(gx->iref, 3, 0);
            break;
        case 1:
            map = GET_REG_FIELD(gx->iref, 3, 6);
            break;
        case 2:
            map = GET_REG_FIELD(gx->iref, 3, 12);
            break;
        case 3:
            map = GET_REG_FIELD(gx->iref, 3, 18);
            break;
        }
        new_imask |= 1 << map;
    }

    if ((gx->bpMask & 0xFF) != new_imask) {
        SET_REG_FIELD(0, gx->bpMask, 8, 0, new_imask);
        GX_WRITE_RAS_REG(gx->bpMask);
        gx->bpSentNot = 0;
    }
}
