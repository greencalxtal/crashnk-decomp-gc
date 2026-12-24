// Dolphin SDK: GXAttr (partial carve, vertex descriptor/format setters).
// Source: doldecomp/dolsdk2004 src/gx/GXAttr.c, 2003-drop forms.
//
// Adapted for Crash Nitro Kart (GCNE7D): GXClearVtxDesc, GXSetVtxAttrFmt,
//     GXSetVtxAttrFmtv and __GXSetVAT (0x8018DFA8..0x8018E74C); DEBUG verification is
//     compiled out.  The two switch jump tables land in .data.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void GXClearVtxDesc(void) {
    gx->vcdLo = 0;
    SET_REG_FIELD(0, gx->vcdLo, 2, 9, 1);
    gx->vcdHi = 0;
    gx->hasNrms = 0;
    gx->hasBiNrms = 0;
    gx->dirtyState |= 8;
}

static inline void SETVAT(u32* va, u32* vb, u32* vc, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 shft) {
    switch (attr) {
    case GX_VA_POS:
        SET_REG_FIELD(0, *va, 1, 0, cnt);
        SET_REG_FIELD(0, *va, 3, 1, type);
        SET_REG_FIELD(0, *va, 5, 4, shft);
        break;
    case GX_VA_NRM:
    case GX_VA_NBT:
        SET_REG_FIELD(0, *va, 3, 10, type);
        if (cnt == GX_NRM_NBT3) {
            SET_REG_FIELD(0, *va, 1, 9, 1);
            SET_REG_FIELD(0, *va, 1, 31, 1);
        } else {
            SET_REG_FIELD(0, *va, 1, 9, cnt);
            SET_REG_FIELD(0, *va, 1, 31, 0);
        }
        break;
    case GX_VA_CLR0:
        SET_REG_FIELD(0, *va, 1, 13, cnt);
        SET_REG_FIELD(0, *va, 3, 14, type);
        break;
    case GX_VA_CLR1:
        SET_REG_FIELD(0, *va, 1, 17, cnt);
        SET_REG_FIELD(0, *va, 3, 18, type);
        break;
    case GX_VA_TEX0:
        SET_REG_FIELD(0, *va, 1, 21, cnt);
        SET_REG_FIELD(0, *va, 3, 22, type);
        SET_REG_FIELD(0, *va, 5, 25, shft);
        break;
    case GX_VA_TEX1:
        SET_REG_FIELD(0, *vb, 1, 0, cnt);
        SET_REG_FIELD(0, *vb, 3, 1, type);
        SET_REG_FIELD(0, *vb, 5, 4, shft);
        break;
    case GX_VA_TEX2:
        SET_REG_FIELD(0, *vb, 1, 9, cnt);
        SET_REG_FIELD(0, *vb, 3, 10, type);
        SET_REG_FIELD(0, *vb, 5, 13, shft);
        break;
    case GX_VA_TEX3:
        SET_REG_FIELD(0, *vb, 1, 18, cnt);
        SET_REG_FIELD(0, *vb, 3, 19, type);
        SET_REG_FIELD(0, *vb, 5, 22, shft);
        break;
    case GX_VA_TEX4:
        SET_REG_FIELD(0, *vb, 1, 27, cnt);
        SET_REG_FIELD(0, *vb, 3, 28, type);
        SET_REG_FIELD(0, *vc, 5, 0, shft);
        break;
    case GX_VA_TEX5:
        SET_REG_FIELD(0, *vc, 1, 5, cnt);
        SET_REG_FIELD(0, *vc, 3, 6, type);
        SET_REG_FIELD(0, *vc, 5, 9, shft);
        break;
    case GX_VA_TEX6:
        SET_REG_FIELD(0, *vc, 1, 14, cnt);
        SET_REG_FIELD(0, *vc, 3, 15, type);
        SET_REG_FIELD(0, *vc, 5, 18, shft);
        break;
    case GX_VA_TEX7:
        SET_REG_FIELD(0, *vc, 1, 23, cnt);
        SET_REG_FIELD(0, *vc, 3, 24, type);
        SET_REG_FIELD(0, *vc, 5, 27, shft);
        break;
    }
}

void GXSetVtxAttrFmt(GXVtxFmt vtxfmt, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac) {
    u32* va = &gx->vatA[vtxfmt];
    u32* vb = &gx->vatB[vtxfmt];
    u32* vc = &gx->vatC[vtxfmt];

    SETVAT(va, vb, vc, attr, cnt, type, frac);
    gx->dirtyState |= 0x10;
    gx->dirtyVAT |= (u8)(1 << (u8)vtxfmt);
}

void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList* list) {
    u32* va = &gx->vatA[vtxfmt];
    u32* vb = &gx->vatB[vtxfmt];
    u32* vc = &gx->vatC[vtxfmt];

    while (list->attr != GX_VA_NULL) {
        SETVAT(va, vb, vc, list->attr, list->cnt, list->type, list->frac);
        list++;
    }
    gx->dirtyState |= 0x10;
    gx->dirtyVAT |= (u8)(1 << (u8)vtxfmt);
}

void __GXSetVAT(void) {
    u8 i;

    for (i = 0; i < 8; i++) {
        if (gx->dirtyVAT & (1 << (u8)i)) {
            GX_WRITE_SOME_REG4(8, i | 0x70, gx->vatA[i], i - 12);
            GX_WRITE_SOME_REG4(8, i | 0x80, gx->vatB[i], i - 12);
            GX_WRITE_SOME_REG4(8, i | 0x90, gx->vatC[i], i - 12);
        }
    }
    gx->dirtyVAT = 0;
}
