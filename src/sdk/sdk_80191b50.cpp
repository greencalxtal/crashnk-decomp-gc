// Dolphin SDK: GXBump (GX TEV indirect helpers), GCNE7D carve
//     0x80191B50..0x80191CA4: GXSetTevDirect, GXSetTevIndBumpST.
// Source: doldecomp/dolsdk2004 src/gx/GXBump.c (SDK candidate; matches retail
//     bytes in this image, objdiff 100 %).
// fn_8019169C (0x9C bytes) is GXSetTevIndirect; called by its retail name.
//
// GXSetTevIndBumpST: the retail switch on matrix_ind leaves s/t
//     uninitialised for matrix values other than GX_ITM_0..GX_ITM_2
//     (the asm reads caller registers there). Kept as in retail.

#include <dolphin/gx.h>

extern "C" void fn_8019169C(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format,
                            GXIndTexBiasSel bias_sel, GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s,
                            GXIndTexWrap wrap_t, GXBool add_prev, GXBool ind_lod,
                            GXIndTexAlphaSel alpha_sel);

extern "C" void GXSetTevDirect(GXTevStageID tev_stage) {
    fn_8019169C(tev_stage, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF, GX_ITW_OFF,
                GX_ITW_OFF, GX_FALSE, GX_FALSE, GX_ITBA_OFF);
}

extern "C" void GXSetTevIndBumpST(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexMtxID matrix_ind) {
    GXIndTexMtxID s;
    GXIndTexMtxID t;

    switch (matrix_ind) {
    case GX_ITM_0:
        s = GX_ITM_S0;
        t = GX_ITM_T0;
        break;
    case GX_ITM_1:
        s = GX_ITM_S1;
        t = GX_ITM_T1;
        break;
    case GX_ITM_2:
        s = GX_ITM_S2;
        t = GX_ITM_T2;
        break;
    }

    fn_8019169C(tev_stage, ind_stage, GX_ITF_8, GX_ITB_ST, s, GX_ITW_0, GX_ITW_0, GX_FALSE,
                GX_FALSE, GX_ITBA_OFF);
    fn_8019169C((GXTevStageID)(tev_stage + 1), ind_stage, GX_ITF_8, GX_ITB_ST, t, GX_ITW_0,
                GX_ITW_0, GX_TRUE, GX_FALSE, GX_ITBA_OFF);
    fn_8019169C((GXTevStageID)(tev_stage + 2), ind_stage, GX_ITF_8, GX_ITB_NONE, GX_ITM_OFF,
                GX_ITW_OFF, GX_ITW_OFF, GX_TRUE, GX_FALSE, GX_ITBA_OFF);
}
