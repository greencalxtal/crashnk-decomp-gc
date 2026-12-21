// Dolphin SDK: GXSetDstAlpha (carved from the GXPixel block, 0x801929D8).
// Split out of GXPixel.c so the unit's byte-matching status there is kept:
// the retail bit-insert form is not reproduced by mwcc, so this unit is
// Equivalent.
//
// Retail: cmode1 low byte = alpha, bit 8 = enable (rlwimi on both fields).

#include <dolphin/gx.h>
#include <dolphin/gx/__gx.h>

void GXSetDstAlpha(GXBool enable, u8 alpha) {
    u32 reg;
    CHECK_GXBEGIN(575, "GXSetDstAlpha");

    reg = gx->cmode1;

    reg = (reg & 0xFFFFFF00) | (alpha & 0xFF);
    reg = (reg & 0xFFFFFEFF) | ((enable & 1) << 8);
    GX_WRITE_RAS_REG(reg);

    gx->cmode1 = reg;
    gx->bpSentNot = 0;
}
