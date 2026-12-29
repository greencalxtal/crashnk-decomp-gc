// Dolphin SDK: GXLight channel-colour part (partial carve).
// Source: doldecomp/dolsdk2004 src/gx/GXLight.c (CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): this carve is
//     GXSetChanAmbColor..GXSetChanCtrl (0x8019040C..0x80190704),
//     split out of GXLight.c because GXLoadLightObjImm (the
//     preceding function, GXLightImm.c) is functionally equivalent
//     but not byte-matching in portable C.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Data: none of its own (all state lives in the GXData object).
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

#ifdef PORT
#define GXCOLOR_AS_U32(color) __builtin_bswap32(*((u32*)&(color)))
#else
#define GXCOLOR_AS_U32(color) (*((u32*)&(color)))
#endif

void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color) {
    u32 reg;
    u32 rgb;
    u32 colIdx;

    CHECK_GXBEGIN(0, "GXSetChanAmbColor");

    switch (chan) {
    case GX_COLOR0:
        reg = gx->ambColor[GX_COLOR0];
        rgb = GXCOLOR_AS_U32(amb_color) >> 8;
        SET_REG_FIELD(0, reg, 24, 8, rgb);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = gx->ambColor[GX_COLOR1];
        rgb = GXCOLOR_AS_U32(amb_color) >> 8;
        SET_REG_FIELD(0, reg, 24, 8, rgb);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->ambColor[GX_COLOR0];
        SET_REG_FIELD(0, reg, 8, 0, amb_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->ambColor[GX_COLOR1];
        SET_REG_FIELD(0, reg, 8, 0, amb_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(amb_color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(amb_color);
        colIdx = 1;
        break;
    default:
        ASSERTMSGLINE(0, 0, "GXSetChanAmbColor: Invalid Channel Id");
        return;
    }

    GX_WRITE_XF_REG(colIdx + 10, reg);
    gx->bpSentNot = 1;
    gx->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color) {
    u32 reg;
    u32 rgb;
    u32 colIdx;

    CHECK_GXBEGIN(0, "GXSetChanMatColor");

    switch (chan) {
    case GX_COLOR0:
        reg = gx->matColor[GX_COLOR0];
        rgb = GXCOLOR_AS_U32(mat_color) >> 8;
        SET_REG_FIELD(0, reg, 24, 8, rgb);
        colIdx = 0;
        break;
    case GX_COLOR1:
        reg = gx->matColor[GX_COLOR1];
        rgb = GXCOLOR_AS_U32(mat_color) >> 8;
        SET_REG_FIELD(0, reg, 24, 8, rgb);
        colIdx = 1;
        break;
    case GX_ALPHA0:
        reg = gx->matColor[GX_COLOR0];
        SET_REG_FIELD(0, reg, 8, 0, mat_color.a);
        colIdx = 0;
        break;
    case GX_ALPHA1:
        reg = gx->matColor[GX_COLOR1];
        SET_REG_FIELD(0, reg, 8, 0, mat_color.a);
        colIdx = 1;
        break;
    case GX_COLOR0A0:
        reg = GXCOLOR_AS_U32(mat_color);
        colIdx = 0;
        break;
    case GX_COLOR1A1:
        reg = GXCOLOR_AS_U32(mat_color);
        colIdx = 1;
        break;
    default:
        ASSERTMSGLINE(0, 0, "GXSetChanMatColor: Invalid Channel Id");
        return;
    }

    GX_WRITE_XF_REG(colIdx + 12, reg);
    gx->bpSentNot = 1;
    gx->matColor[colIdx] = reg;
}

void GXSetNumChans(u8 nChans) {
    CHECK_GXBEGIN(0, "GXSetNumChans");
    ASSERTMSGLINE(0, nChans <= 2, "GXSetNumChans: nChans > 2");

    SET_REG_FIELD(0, gx->genMode, 3, 4, nChans);
    GX_WRITE_XF_REG(9, nChans);
    gx->dirtyState |= 4;
}

void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn) {
    u32 reg;
    u32 idx;

    CHECK_GXBEGIN(0, "GXSetChanCtrl");

    ASSERTMSGLINE(0, chan >= GX_COLOR0 && chan <= GX_COLOR1A1, "GXSetChanCtrl: Invalid Channel Id");

    idx = chan & 0x3;

    reg = 0;
    SET_REG_FIELD(0, reg, 1, 1, enable);
    SET_REG_FIELD(0, reg, 1, 0, mat_src);
    SET_REG_FIELD(0, reg, 1, 6, amb_src);

    SET_REG_FIELD(0, reg, 2, 7, (attn_fn == 0) ? 0 : diff_fn);
    SET_REG_FIELD(0, reg, 1, 9, (attn_fn != 2));
    SET_REG_FIELD(0, reg, 1, 10, (attn_fn != 0));

    SET_REG_FIELD(0, reg, 4, 2, light_mask & 0xF);
    SET_REG_FIELD(0, reg, 4, 11, (light_mask >> 4) & 0xF);

    GX_WRITE_XF_REG(idx + 14, reg);

    if (chan == GX_COLOR0A0) {
        GX_WRITE_XF_REG(16, reg);
    } else if (chan == GX_COLOR1A1) {
        GX_WRITE_XF_REG(17, reg);
    }

    gx->bpSentNot = 1;
}
