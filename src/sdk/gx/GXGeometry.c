// Dolphin SDK: GXGeometry.
// Source: doldecomp/dolsdk2004 src/gx/GXGeometry.c, with the 2003-drop
//     forms of __GXSetDirtyState (direct gx->dirtyState tests) and
//     GXSetCullMode (unconditional switch) from dolsdk2001.
//
// Adapted for Crash Nitro Kart (GCNE7D): GXGetLineWidth and
//     GXGetCullMode are absent from this drop's GXGeometry text
//     (GXGetPointSize is present); DEBUG verification is compiled out.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: .text 0x8018F0EC..0x8018F4BC.
// Data: none of its own (all state lives in the GXData object behind `gx`).
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void __GXSetDirtyState(void) {
    if (gx->dirtyState & 1) {
        __GXSetSUTexRegs();
    }
    if (gx->dirtyState & 2) {
        __GXUpdateBPMask();
    }
    if (gx->dirtyState & 4) {
        __GXSetGenMode();
    }
    if (gx->dirtyState & 8) {
        __GXSetVCD();
    }
    if (gx->dirtyState & 0x10) {
        __GXSetVAT();
    }
    if (gx->dirtyState & 0x18) {
        __GXCalculateVLim();
    }

    gx->dirtyState = 0;
}

void GXBegin(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts) {
    ASSERTMSGLINE(0, vtxfmt < GX_MAX_VTXFMT, "GXBegin: Format Index is out of range");

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32*)&gx->vNumNot == 0) {
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(vtxfmt | type);
    GX_WRITE_U16(nverts);
}

void __GXSendFlushPrim(void) {
    u32 i;
    u32 numD = gx->vNum * gx->vLim;

    GX_WRITE_U8(0x98);
    GX_WRITE_U16(gx->vNum);
    for (i = 0; i < numD; i += 4) {
        GX_WRITE_U32(0);
    }
    gx->bpSentNot = 1;
}

void GXSetLineWidth(u8 width, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(0, "GXSetLineWidth");
    SET_REG_FIELD(0, gx->lpSize, 8, 0, width);
    SET_REG_FIELD(0, gx->lpSize, 3, 16, texOffsets);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXSetPointSize(u8 pointSize, GXTexOffset texOffsets) {
    CHECK_GXBEGIN(0, "GXSetPointSize");
    SET_REG_FIELD(0, gx->lpSize, 8, 8, pointSize);
    SET_REG_FIELD(0, gx->lpSize, 3, 19, texOffsets);
    GX_WRITE_RAS_REG(gx->lpSize);
    gx->bpSentNot = 0;
}

void GXGetPointSize(u8* pointSize, GXTexOffset* texOffsets) {
    ASSERTMSGLINE(0, pointSize != NULL && texOffsets != NULL, "GXGet*: invalid null pointer");

    *pointSize = (int)GET_REG_FIELD(gx->lpSize, 8, 8);
    *texOffsets = GET_REG_FIELD(gx->lpSize, 3, 19);
}

void GXEnableTexOffsets(GXTexCoordID coord, u8 line_enable, u8 point_enable) {
    CHECK_GXBEGIN(0, "GXEnableTexOffsets");

    ASSERTMSGLINE(0, coord < GX_MAX_TEXCOORD, "GXEnableTexOffsets: Invalid coordinate Id");

    SET_REG_FIELD(0, gx->suTs0[coord], 1, 18, line_enable);
    SET_REG_FIELD(0, gx->suTs0[coord], 1, 19, point_enable);
    GX_WRITE_RAS_REG(gx->suTs0[coord]);
    gx->bpSentNot = 0;
}

void GXSetCullMode(GXCullMode mode) {
    GXCullMode hwMode;

    CHECK_GXBEGIN(0, "GXSetCullMode");
    switch (mode) {
    case GX_CULL_FRONT:
        hwMode = GX_CULL_BACK;
        break;
    case GX_CULL_BACK:
        hwMode = GX_CULL_FRONT;
        break;
    default:
        hwMode = mode;
        break;
    }
    SET_REG_FIELD(0, gx->genMode, 2, 14, hwMode);
    gx->dirtyState |= 4;
}

void GXSetCoPlanar(GXBool enable) {
    u32 reg;

    CHECK_GXBEGIN(0, "GXSetCoPlanar");

    SET_REG_FIELD(0, gx->genMode, 1, 19, enable);
    reg = 0xFE080000;
    GX_WRITE_RAS_REG(reg);
    GX_WRITE_RAS_REG(gx->genMode);
}

void __GXSetGenMode(void) {
    GX_WRITE_RAS_REG(gx->genMode);
    gx->bpSentNot = 0;
}
