// Dolphin SDK: GXSetFieldMask, GXSetFieldMode (GXPixel), carve 0x80192A14..0x80192AC8.
// Source: doldecomp/dolsdk2004 src/gx/GXPixel.c.

#include <dolphin/gx.h>
extern "C" {
#include <dolphin/gx/__gx.h>
}

extern "C" void GXSetFieldMask(u8 odd_mask, u8 even_mask) {
    u32 reg = 0;

    SET_REG_FIELD(0, reg, 1, 0, even_mask);
    SET_REG_FIELD(0, reg, 1, 1, odd_mask);
    SET_REG_FIELD(0, reg, 8, 24, 0x44);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

extern "C" void GXSetFieldMode(u8 field_mode, u8 half_aspect_ratio) {
    u32 reg;

    SET_REG_FIELD(0, gx->lpSize, 1, 22, half_aspect_ratio);
    GX_WRITE_RAS_REG(gx->lpSize);
    __GXFlushTextureState();
    reg = field_mode | 0x68000000;
    GX_WRITE_RAS_REG(reg);
    __GXFlushTextureState();
}
