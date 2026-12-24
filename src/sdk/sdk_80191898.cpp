// Dolphin SDK GXBump: GXSetIndTexCoordScale, DOL .text 0x80191898-0x80191A14 (GCNE7D).

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern "C" void GXSetIndTexCoordScale(GXIndTexStageID ind_state, GXIndTexScale scale_s,
                                      GXIndTexScale scale_t) {
    switch (ind_state) {
    case GX_INDTEXSTAGE0:
        SET_REG_FIELD(0, gx->IndTexScale0, 4, 0, scale_s);
        SET_REG_FIELD(0, gx->IndTexScale0, 4, 4, scale_t);
        SET_REG_FIELD(0, gx->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_RAS_REG(gx->IndTexScale0);
        break;
    case GX_INDTEXSTAGE1:
        SET_REG_FIELD(0, gx->IndTexScale0, 4, 8, scale_s);
        SET_REG_FIELD(0, gx->IndTexScale0, 4, 12, scale_t);
        SET_REG_FIELD(0, gx->IndTexScale0, 8, 24, 0x25);
        GX_WRITE_RAS_REG(gx->IndTexScale0);
        break;
    case GX_INDTEXSTAGE2:
        SET_REG_FIELD(0, gx->IndTexScale1, 4, 0, scale_s);
        SET_REG_FIELD(0, gx->IndTexScale1, 4, 4, scale_t);
        SET_REG_FIELD(0, gx->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_RAS_REG(gx->IndTexScale1);
        break;
    case GX_INDTEXSTAGE3:
        SET_REG_FIELD(0, gx->IndTexScale1, 4, 8, scale_s);
        SET_REG_FIELD(0, gx->IndTexScale1, 4, 12, scale_t);
        SET_REG_FIELD(0, gx->IndTexScale1, 8, 24, 0x26);
        GX_WRITE_RAS_REG(gx->IndTexScale1);
        break;
    }
    gx->bpSentNot = 0;
}
