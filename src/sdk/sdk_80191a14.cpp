// Dolphin SDK: GXSetIndTexOrder (GXBump), DOL .text 0x80191A14-0x80191B28 (GCNE7D).
// Source: doldecomp/dolsdk2004 src/gx/GXBump.c (the 2003 drop layout of __GXData).
// Kept under the placeholder symbol fn_80191A14: src/ig/igA_800E61A4.cpp calls it by that name.

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern "C" void fn_80191A14(s32 ind_stage, s32 tex_coord, s32 tex_map) {
    switch (ind_stage) {
    case GX_INDTEXSTAGE0:
        SET_REG_FIELD(0, gx->iref, 3, 0, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 3, tex_coord);
        break;
    case GX_INDTEXSTAGE1:
        SET_REG_FIELD(0, gx->iref, 3, 6, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 9, tex_coord);
        break;
    case GX_INDTEXSTAGE2:
        SET_REG_FIELD(0, gx->iref, 3, 12, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 15, tex_coord);
        break;
    case GX_INDTEXSTAGE3:
        SET_REG_FIELD(0, gx->iref, 3, 18, tex_map);
        SET_REG_FIELD(0, gx->iref, 3, 21, tex_coord);
        break;
    }
    GX_WRITE_RAS_REG(gx->iref);
    gx->dirtyState |= 3;
    gx->bpSentNot = 0;
}
