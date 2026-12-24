// Dolphin SDK: GXAttr (partial carve).
// Source: doldecomp/dolsdk2001 src/gx/GXAttr.c (CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): 0x8018D988..0x8018DE84 only
//     (__GXXfVtxSpecs, GXSetVtxDesc, __GXSetVCD).  GXSetVtxDesc's switch table
//     (.data 0x8022C330, 0x68 bytes) is owned by this unit.  __GXXfVtxSpecs
//     keeps the release-build form: no vNum check, bpSentNot = 1.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void __GXXfVtxSpecs(void) {
    u32 nCols = 0;
    u32 nNrm;
    u32 nTex;
    u32 reg;

    nCols = GET_REG_FIELD(gx->vcdLo, 2, 13) ? 1 : 0;
    nCols += GET_REG_FIELD(gx->vcdLo, 2, 15) ? 1 : 0;
    nNrm = gx->hasBiNrms ? 2 : gx->hasNrms ? 1 : 0;
    nTex = 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 0) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 2) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 4) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 6) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 8) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 10) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 12) ? 1 : 0;
    nTex += GET_REG_FIELD(gx->vcdHi, 2, 14) ? 1 : 0;
    reg = (nCols) | (nNrm << 2) | (nTex << 4);
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(0x1008);
    GX_WRITE_U32(reg);
    gx->bpSentNot = 1;
}

void GXSetVtxDesc(GXAttr attr, GXAttrType type) {
    switch (attr) {
    case GX_VA_PNMTXIDX:   SET_REG_FIELD(0, gx->vcdLo, 1, 0, type); break;
    case GX_VA_TEX0MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 1, type); break;
    case GX_VA_TEX1MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 2, type); break;
    case GX_VA_TEX2MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 3, type); break;
    case GX_VA_TEX3MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 4, type); break;
    case GX_VA_TEX4MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 5, type); break;
    case GX_VA_TEX5MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 6, type); break;
    case GX_VA_TEX6MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 7, type); break;
    case GX_VA_TEX7MTXIDX: SET_REG_FIELD(0, gx->vcdLo, 1, 8, type); break;
    case GX_VA_POS:        SET_REG_FIELD(0, gx->vcdLo, 2, 9, type); break;
    case GX_VA_NRM:
        if (type != GX_NONE) {
            gx->hasNrms = 1;
            gx->hasBiNrms = 0;
            gx->nrmType = type;
        } else {
            gx->hasNrms = 0;
        }
        break;
    case GX_VA_NBT:
        if (type != GX_NONE) {
            gx->hasBiNrms = 1;
            gx->hasNrms = 0;
            gx->nrmType = type;
        } else {
            gx->hasBiNrms = 0;
        }
        break;
    case GX_VA_CLR0: SET_REG_FIELD(0, gx->vcdLo, 2, 13, type); break;
    case GX_VA_CLR1: SET_REG_FIELD(0, gx->vcdLo, 2, 15, type); break;
    case GX_VA_TEX0: SET_REG_FIELD(0, gx->vcdHi, 2, 0, type); break;
    case GX_VA_TEX1: SET_REG_FIELD(0, gx->vcdHi, 2, 2, type); break;
    case GX_VA_TEX2: SET_REG_FIELD(0, gx->vcdHi, 2, 4, type); break;
    case GX_VA_TEX3: SET_REG_FIELD(0, gx->vcdHi, 2, 6, type); break;
    case GX_VA_TEX4: SET_REG_FIELD(0, gx->vcdHi, 2, 8, type); break;
    case GX_VA_TEX5: SET_REG_FIELD(0, gx->vcdHi, 2, 10, type); break;
    case GX_VA_TEX6: SET_REG_FIELD(0, gx->vcdHi, 2, 12, type); break;
    case GX_VA_TEX7: SET_REG_FIELD(0, gx->vcdHi, 2, 14, type); break;
    }
    if (gx->hasNrms || gx->hasBiNrms) {
        SET_REG_FIELD(0, gx->vcdLo, 2, 11, gx->nrmType);
    } else {
        SET_REG_FIELD(0, gx->vcdLo, 2, 11, 0);
    }
    gx->dirtyState |= 8;
}

void __GXSetVCD(void) {
    GX_WRITE_SOME_REG4(8, 0x50, gx->vcdLo, -12);
    GX_WRITE_SOME_REG4(8, 0x60, gx->vcdHi, -12);
    __GXXfVtxSpecs();
}
