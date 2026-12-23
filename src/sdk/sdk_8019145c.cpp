// Dolphin SDK GX, DOL unit .text 0x8019145C-0x80191898 (CNK, GCNE7D).
//   __GXSetTmemConfig   0x8019145C  TMEM bank setup, BP writes 0x8C..0xB3
//   fn_8019169C         0x8019169C  GXSetTevIndirect: BP IND_CMD0+stage (GXBump.h)
//   fn_80191738         0x80191738  GXSetIndTexMtx: BP IND_MTX rows (GXBump.h)
// Names follow symbols.txt; the GXBump.h prototypes are GXSetTevIndirect and GXSetIndTexMtx.
// Equivalent C written from the retail asm, not byte-matched.
// Data: lbl_80298280 (1024.0f, the IND_MTX scale) is inlined as a literal.

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern "C" {

void __GXSetTmemConfig(s32 config) {
    switch (config) {
    case 1:
        GX_WRITE_RAS_REG(0x8C0D8000);
        GX_WRITE_RAS_REG(0x900DC000);
        GX_WRITE_RAS_REG(0x8D0D8800);
        GX_WRITE_RAS_REG(0x910DC800);
        GX_WRITE_RAS_REG(0x8E0D9000);
        GX_WRITE_RAS_REG(0x920DD000);
        GX_WRITE_RAS_REG(0x8F0D9800);
        GX_WRITE_RAS_REG(0x930DD800);
        GX_WRITE_RAS_REG(0xAC0DA000);
        GX_WRITE_RAS_REG(0xB00DE000);
        GX_WRITE_RAS_REG(0xAD0DA800);
        GX_WRITE_RAS_REG(0xB10DE800);
        GX_WRITE_RAS_REG(0xAE0DB000);
        GX_WRITE_RAS_REG(0xB20DF000);
        GX_WRITE_RAS_REG(0xAF0DB800);
        GX_WRITE_RAS_REG(0xB30DF800);
        break;
    default:
        GX_WRITE_RAS_REG(0x8C0D8000);
        GX_WRITE_RAS_REG(0x900DC000);
        GX_WRITE_RAS_REG(0x8D0D8400);
        GX_WRITE_RAS_REG(0x910DC400);
        GX_WRITE_RAS_REG(0x8E0D8800);
        GX_WRITE_RAS_REG(0x920DC800);
        GX_WRITE_RAS_REG(0x8F0D8C00);
        GX_WRITE_RAS_REG(0x930DCC00);
        GX_WRITE_RAS_REG(0xAC0D9000);
        GX_WRITE_RAS_REG(0xB00DD000);
        GX_WRITE_RAS_REG(0xAD0D9400);
        GX_WRITE_RAS_REG(0xB10DD400);
        GX_WRITE_RAS_REG(0xAE0D9800);
        GX_WRITE_RAS_REG(0xB20DD800);
        GX_WRITE_RAS_REG(0xAF0D9C00);
        GX_WRITE_RAS_REG(0xB30DDC00);
    }
}

void fn_8019169C(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format,
                 GXIndTexBiasSel bias_sel, GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s,
                 GXIndTexWrap wrap_t, GXBool add_prev, GXBool ind_lod,
                 GXIndTexAlphaSel alpha_sel) {
    u32 reg = ind_stage;

    // Field-by-field insert, each field cleared before it is or'ed in.
    reg = (reg & ~0xC) | ((u32)format << 2);
    reg = (reg & ~0x70) | ((u32)bias_sel << 4);
    reg = (reg & ~0x180) | ((u32)alpha_sel << 7);
    reg = (reg & ~0x1E00) | ((u32)matrix_sel << 9);
    reg = (reg & ~0xE000) | ((u32)wrap_s << 13);
    reg = (reg & ~0x70000) | ((u32)wrap_t << 16);
    reg = (reg & ~0x80000) | ((u32)ind_lod << 19);
    reg = (reg & ~0x100000) | ((u32)add_prev << 20);
    GX_WRITE_RAS_REG((((u32)tev_stage + 0x10) << 24) | (reg & 0xFFFFFF));
    gx->bpSentNot = 0;
}

void fn_80191738(GXIndTexMtxID mtx_sel, const f32 offset[2][3], s8 scale_exp) {
    u32 row;
    u32 sc;
    s32 m00, m01, m02, m10, m11, m12;

    // ITM_0..2 / S0..2 / T0..2 map to row 0..2; anything else falls to row 0.
    switch (mtx_sel) {
    case GX_ITM_1:
    case GX_ITM_S1:
    case GX_ITM_T1:
        row = 1;
        break;
    case GX_ITM_2:
    case GX_ITM_S2:
    case GX_ITM_T2:
        row = 2;
        break;
    default:
        row = 0;
        break;
    }

    m00 = (s32)(offset[0][0] * 1024.0f);
    m01 = (s32)(offset[0][1] * 1024.0f);
    m02 = (s32)(offset[0][2] * 1024.0f);
    m10 = (s32)(offset[1][0] * 1024.0f);
    m11 = (s32)(offset[1][1] * 1024.0f);
    m12 = (s32)(offset[1][2] * 1024.0f);

    // 6-bit scale (scale_exp + 17), 2 bits in each of the three rows.
    sc = (u32)(scale_exp + 17) & 0x3F;

    GX_WRITE_RAS_REG(((3 * row + 6) << 24) | (((u32)m10 & 0x7FF) << 11) | ((u32)m00 & 0x7FF) |
                     ((sc & 0x3) << 22));
    GX_WRITE_RAS_REG(((3 * row + 7) << 24) | (((u32)m11 & 0x7FF) << 11) | ((u32)m01 & 0x7FF) |
                     (((sc >> 2) & 0x3) << 22));
    GX_WRITE_RAS_REG(((3 * row + 8) << 24) | (((u32)m12 & 0x7FF) << 11) | ((u32)m02 & 0x7FF) |
                     (((sc >> 4) & 0x3) << 22));
    gx->bpSentNot = 0;
}

}
