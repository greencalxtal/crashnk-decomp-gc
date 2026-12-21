// Dolphin SDK: GXFrameBuf (partial carve).
// Source: doldecomp/dolsdk2004 src/gx/GXFrameBuf.c (CC0-style SDK source).
//
// Adapted for Crash Nitro Kart (GCNE7D): this carve is
//     GXSetDispCopySrc..GXClearBoundingBox (0x8018F4BC..0x801900B8).  The
//     GXRenderModeObj table, GXAdjustForOverscan and GXGetNumXfbLines
//     are not in this text range in the 2003 drop, so they are not
//     defined here; __GXGetNumXfbLines is the static helper inlined
//     into GXGetYScaleFactor/GXSetDispCopyYScale.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: .text 0x8018F4BC..0x801900B8, .sdata2 0x80298200..0x80298210
//     (256.0f and the float->unsigned conversion magic used by
//     GXGetYScaleFactor/GXSetDispCopyYScale).
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    CHECK_GXBEGIN(1235, "GXSetDispCopySrc");

    gx->cpDispSrc = 0;
    SET_REG_FIELD(1238, gx->cpDispSrc, 10,  0, left);
    SET_REG_FIELD(1239, gx->cpDispSrc, 10, 10, top);
    SET_REG_FIELD(1239, gx->cpDispSrc,  8, 24, 0x49);

    gx->cpDispSize = 0;
    SET_REG_FIELD(1243, gx->cpDispSize, 10,  0, wd - 1);
    SET_REG_FIELD(1244, gx->cpDispSize, 10, 10, ht - 1);
    SET_REG_FIELD(1244, gx->cpDispSize,  8, 24, 0x4A);
}

void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    CHECK_GXBEGIN(1263, "GXSetTexCopySrc");

    gx->cpTexSrc = 0;
    SET_REG_FIELD(1266, gx->cpTexSrc, 10,  0, left);
    SET_REG_FIELD(1267, gx->cpTexSrc, 10, 10, top);
    SET_REG_FIELD(1267, gx->cpTexSrc,  8, 24, 0x49);

    gx->cpTexSize = 0;
    SET_REG_FIELD(1271, gx->cpTexSize, 10,  0, wd - 1);
    SET_REG_FIELD(1272, gx->cpTexSize, 10, 10, ht - 1);
    SET_REG_FIELD(1272, gx->cpTexSize,  8, 24, 0x4A);
}

void GXSetDispCopyDst(u16 wd, u16 ht) {
    u16 stride;

    ASSERTMSGLINE(1293, (wd & 0xF) == 0, "GXSetDispCopyDst: Width must be a multiple of 16");
    CHECK_GXBEGIN(1294, "GXSetDispCopyDst");

    stride = (int)wd * 2;
    gx->cpDispStride = 0;
    SET_REG_FIELD(1300, gx->cpDispStride, 10,  0, (stride >> 5) );
    SET_REG_FIELD(1300, gx->cpDispStride,  8, 24, 0x4D);
}

void GXSetTexCopyDst(u16 wd, u16 ht, GXTexFmt fmt, GXBool mipmap) {
    u32 rowTiles;
    u32 colTiles;
    u32 cmpTiles;
    u32 peTexFmt;
    u32 peTexFmtH;

    CHECK_GXBEGIN(1327, "GXSetTexCopyDst");

    gx->cpTexZ = 0;
    peTexFmt = fmt & 0xF;
    ASSERTMSGLINEV(1358, peTexFmt < 13, "%s: invalid texture format", "GXSetTexCopyDst");

    if (fmt == GX_TF_Z16) {
        peTexFmt = 0xB;
    }

    switch (fmt) {
    case GX_TF_I4:
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_IA8:
    case GX_CTF_YUVA8:
        SET_REG_FIELD(0, gx->cpTex, 2, 15, 3);
        break;
    default:
        SET_REG_FIELD(0, gx->cpTex, 2, 15, 2);
        break;
    }

    gx->cpTexZ = (fmt & _GX_TF_ZTF) == _GX_TF_ZTF;
    peTexFmtH = (peTexFmt >> 3) & 1;
    !peTexFmt;
    SET_REG_FIELD(1381, gx->cpTex, 1, 3, peTexFmtH);
    peTexFmt = peTexFmt & 7;
    __GetImageTileCount(fmt, wd, ht, &rowTiles, &colTiles, &cmpTiles);

    gx->cpTexStride = 0;
    SET_REG_FIELD(1390, gx->cpTexStride, 10,  0, rowTiles * cmpTiles);
    SET_REG_FIELD(1392, gx->cpTexStride,  8, 24, 0x4D);
    SET_REG_FIELD(1392, gx->cpTex, 1, 9, mipmap);
    SET_REG_FIELD(1393, gx->cpTex, 3, 4, peTexFmt);
}

void GXSetDispCopyFrame2Field(GXCopyMode mode) {
    CHECK_GXBEGIN(1410, "GXSetDispCopyFrame2Field");
    SET_REG_FIELD(1411, gx->cpDisp, 2, 12, mode);
    SET_REG_FIELD(1411, gx->cpTex, 2, 12, 0);
}

void GXSetCopyClamp(GXFBClamp clamp) {
    u8 clmpB;
    u8 clmpT;

    CHECK_GXBEGIN(1431, "GXSetCopyClamp");

    clmpT = (clamp & GX_CLAMP_TOP) == 1;
    clmpB = (clamp & GX_CLAMP_BOTTOM) == 2;

    SET_REG_FIELD(1435, gx->cpDisp, 1, 0, clmpT);
    SET_REG_FIELD(1436, gx->cpDisp, 1, 1, clmpB);

    SET_REG_FIELD(1438, gx->cpTex, 1, 0, clmpT);
    SET_REG_FIELD(1439, gx->cpTex, 1, 1, clmpB);
}

static inline u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale) {
    u32 count;
    u32 realHt;
    u32 iScaleD;

    count = (efbHt - 1) * 0x100;
    realHt = (count / iScale) + 1;

    iScaleD = iScale;

    if (iScaleD > 0x80 && iScaleD < 0x100) {
        while (iScaleD % 2 == 0) {
            iScaleD /= 2;
        }

        if (efbHt % iScaleD == 0) {
            realHt++;
        }
    }

    if (realHt > 0x400) {
        realHt = 0x400;
    }

    return realHt;
}

f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight) {
    f32 fScale;
    f32 yScale;
    u32 iScale;
    u32 tgtHt;
    u32 realHt;

    ASSERTMSGLINE(1510, xfbHeight <= 1024, "GXGetYScaleFactor: Display copy only supports up to 1024 lines.\n");
    ASSERTMSGLINE(1512, efbHeight <= xfbHeight, "GXGetYScaleFactor: EFB height should not be greater than XFB height.\n");

    tgtHt = xfbHeight;
    yScale = (f32)xfbHeight / (f32)efbHeight;
    iScale = (u32)(256.0f / yScale) & 0x1FF;
    realHt = __GXGetNumXfbLines(efbHeight, iScale);

    while (realHt > xfbHeight) {
        tgtHt--;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    fScale = yScale;
    while (realHt < xfbHeight) {
        fScale = yScale;
        tgtHt++;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines(efbHeight, iScale);
    }

    return fScale;
}

u32 GXSetDispCopyYScale(f32 vscale) {
    u8 enable;
    u32 iScale;
    u32 ht;
    u32 reg;

    CHECK_GXBEGIN(1557, "GXSetDispCopyYScale");

    ASSERTMSGLINE(1559, vscale >= 1.0f, "GXSetDispCopyYScale: Vertical scale must be >= 1.0");

    iScale = (u32) (256.0f / vscale) & 0x1FF;
    enable = (iScale != 256);

    reg = 0;
    SET_REG_FIELD(1566, reg, 9, 0, iScale);
    SET_REG_FIELD(1566, reg, 8, 24, 0x4E);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
    SET_REG_FIELD(1571, gx->cpDisp, 1, 10, enable);
    ht = (u32)GET_REG_FIELD(gx->cpDispSize, 10, 10) + 1;
    return __GXGetNumXfbLines(ht, iScale);
}

void GXSetCopyClear(GXColor clear_clr, u32 clear_z) {
    u32 reg;

    CHECK_GXBEGIN(1596, "GXSetCopyClear");
    ASSERTMSGLINE(1598, clear_z <= 0xFFFFFF, "GXSetCopyClear: Z clear value is out of range");

    reg = 0;
    SET_REG_FIELD(1601, reg, 8, 0, clear_clr.r);
    SET_REG_FIELD(1602, reg, 8, 8, clear_clr.a);
    SET_REG_FIELD(1602, reg, 8, 24, 0x4F);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    SET_REG_FIELD(1607, reg, 8, 0, clear_clr.b);
    SET_REG_FIELD(1608, reg, 8, 8, clear_clr.g);
    SET_REG_FIELD(1608, reg, 8, 24, 0x50);
    GX_WRITE_RAS_REG(reg);

    reg = 0;
    SET_REG_FIELD(1613, reg, 24, 0, clear_z);
    SET_REG_FIELD(1613, reg, 8, 24, 0x51);
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}

void GXSetCopyFilter(GXBool aa, u8 sample_pattern[12][2], GXBool vf, u8 vfilter[7]) {
    u32 msLoc[4];
    u32 coeff0;
    u32 coeff1;

    CHECK_GXBEGIN(1641, "GXSetCopyFilter");

    if (aa != 0) {
        msLoc[0] = 0;
        SET_REG_FIELD(1645, msLoc[0], 4,  0, sample_pattern[0][0]);
        SET_REG_FIELD(1646, msLoc[0], 4,  4, sample_pattern[0][1]);
        SET_REG_FIELD(1647, msLoc[0], 4,  8, sample_pattern[1][0]);
        SET_REG_FIELD(1648, msLoc[0], 4, 12, sample_pattern[1][1]);
        SET_REG_FIELD(1649, msLoc[0], 4, 16, sample_pattern[2][0]);
        SET_REG_FIELD(1650, msLoc[0], 4, 20, sample_pattern[2][1]);
        SET_REG_FIELD(1651, msLoc[0], 8, 24, 1);

        msLoc[1] = 0;
        SET_REG_FIELD(1654, msLoc[1], 4,  0, sample_pattern[3][0]);
        SET_REG_FIELD(1655, msLoc[1], 4,  4, sample_pattern[3][1]);
        SET_REG_FIELD(1656, msLoc[1], 4,  8, sample_pattern[4][0]);
        SET_REG_FIELD(1657, msLoc[1], 4, 12, sample_pattern[4][1]);
        SET_REG_FIELD(1658, msLoc[1], 4, 16, sample_pattern[5][0]);
        SET_REG_FIELD(1659, msLoc[1], 4, 20, sample_pattern[5][1]);
        SET_REG_FIELD(1660, msLoc[1], 8, 24, 2);

        msLoc[2] = 0;
        SET_REG_FIELD(1663, msLoc[2], 4,  0, sample_pattern[6][0]);
        SET_REG_FIELD(1664, msLoc[2], 4,  4, sample_pattern[6][1]);
        SET_REG_FIELD(1665, msLoc[2], 4,  8, sample_pattern[7][0]);
        SET_REG_FIELD(1666, msLoc[2], 4, 12, sample_pattern[7][1]);
        SET_REG_FIELD(1667, msLoc[2], 4, 16, sample_pattern[8][0]);
        SET_REG_FIELD(1668, msLoc[2], 4, 20, sample_pattern[8][1]);
        SET_REG_FIELD(1669, msLoc[2], 8, 24, 3);

        msLoc[3] = 0;
        SET_REG_FIELD(1672, msLoc[3], 4,  0, sample_pattern[9][0]);
        SET_REG_FIELD(1673, msLoc[3], 4,  4, sample_pattern[9][1]);
        SET_REG_FIELD(1674, msLoc[3], 4,  8, sample_pattern[10][0]);
        SET_REG_FIELD(1675, msLoc[3], 4, 12, sample_pattern[10][1]);
        SET_REG_FIELD(1676, msLoc[3], 4, 16, sample_pattern[11][0]);
        SET_REG_FIELD(1677, msLoc[3], 4, 20, sample_pattern[11][1]);
        SET_REG_FIELD(1678, msLoc[3], 8, 24, 4);
    } else {
        msLoc[0] = 0x01666666;
        msLoc[1] = 0x02666666;
        msLoc[2] = 0x03666666;
        msLoc[3] = 0x04666666;
    }

    GX_WRITE_RAS_REG(msLoc[0]);
    GX_WRITE_RAS_REG(msLoc[1]);
    GX_WRITE_RAS_REG(msLoc[2]);
    GX_WRITE_RAS_REG(msLoc[3]);

    coeff0 = 0;
    SET_REG_FIELD(0, coeff0, 8, 24, 0x53);
    coeff1 = 0;
    SET_REG_FIELD(0, coeff1, 8, 24, 0x54);

    if (vf != 0) {
        SET_REG_FIELD(1702, coeff0, 6,  0, vfilter[0]);
        SET_REG_FIELD(1703, coeff0, 6,  6, vfilter[1]);
        SET_REG_FIELD(1704, coeff0, 6, 12, vfilter[2]);
        SET_REG_FIELD(1705, coeff0, 6, 18, vfilter[3]);
        SET_REG_FIELD(1706, coeff1, 6,  0, vfilter[4]);
        SET_REG_FIELD(1707, coeff1, 6,  6, vfilter[5]);
        SET_REG_FIELD(1708, coeff1, 6, 12, vfilter[6]);
    } else {
        SET_REG_FIELD(0, coeff0, 6,  0, 0);
        SET_REG_FIELD(0, coeff0, 6,  6, 0);
        SET_REG_FIELD(0, coeff0, 6, 12, 21);
        SET_REG_FIELD(0, coeff0, 6, 18, 22);
        SET_REG_FIELD(0, coeff1, 6,  0, 21);
        SET_REG_FIELD(0, coeff1, 6,  6,  0);
        SET_REG_FIELD(0, coeff1, 6, 12,  0);
    }

    GX_WRITE_RAS_REG(coeff0);
    GX_WRITE_RAS_REG(coeff1);
    gx->bpSentNot = 0;
}

void GXSetDispCopyGamma(GXGamma gamma) {
    CHECK_GXBEGIN(1741, "GXSetDispCopyGamma");
    SET_REG_FIELD(1742, gx->cpDisp, 2, 7, gamma);
}

void GXCopyDisp(void* dest, GXBool clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    u8 changePeCtrl;

    CHECK_GXBEGIN(1833, "GXCopyDisp");

#if DEBUG
    __GXVerifCopy(dest, clear);
#endif

    if (clear) {
        reg = gx->zmode;
        SET_REG_FIELD(0, reg, 1, 0, 1);
        SET_REG_FIELD(0, reg, 3, 1, 7);
        GX_WRITE_RAS_REG(reg);

        reg = gx->cmode0;
        SET_REG_FIELD(0, reg, 1, 0, 0);
        SET_REG_FIELD(0, reg, 1, 1, 0);
        GX_WRITE_RAS_REG(reg);
    }

    changePeCtrl = FALSE;

    if ((clear || (u32)GET_REG_FIELD(gx->peCtrl, 3, 0) == 3) && (u32)GET_REG_FIELD(gx->peCtrl, 1, 6) == 1) {
        changePeCtrl = TRUE;
        tempPeCtrl = gx->peCtrl;
        SET_REG_FIELD(0, tempPeCtrl, 1, 6, 0);
        GX_WRITE_RAS_REG(tempPeCtrl);
    }

    GX_WRITE_RAS_REG(gx->cpDispSrc);
    GX_WRITE_RAS_REG(gx->cpDispSize);
    GX_WRITE_RAS_REG(gx->cpDispStride);

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    SET_REG_FIELD(1872, reg, 21, 0, phyAddr >> 5);
    SET_REG_FIELD(1876, reg, 8, 24, 0x4B);
    GX_WRITE_RAS_REG(reg);

    SET_REG_FIELD(1876, gx->cpDisp, 1, 11, clear);
    SET_REG_FIELD(1876, gx->cpDisp, 1, 14, 1);
    SET_REG_FIELD(1876, gx->cpDisp, 8, 24, 0x52);
    GX_WRITE_RAS_REG(gx->cpDisp);

    if (clear) {
        GX_WRITE_RAS_REG(gx->zmode);
        GX_WRITE_RAS_REG(gx->cmode0);
    }

    if (changePeCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
    }

    gx->bpSentNot = 0;
}

void GXCopyTex(void* dest, GXBool clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    u8 changePeCtrl;

    CHECK_GXBEGIN(1916, "GXCopyTex");

#if DEBUG
    __GXVerifCopy(dest, clear);
#endif
    if (clear) {
        reg = gx->zmode;
        SET_REG_FIELD(0, reg, 1, 0, 1);
        SET_REG_FIELD(0, reg, 3, 1, 7);
        GX_WRITE_RAS_REG(reg);

        reg = gx->cmode0;
        SET_REG_FIELD(0, reg, 1, 0, 0);
        SET_REG_FIELD(0, reg, 1, 1, 0);
        GX_WRITE_RAS_REG(reg);
    }

    changePeCtrl = 0;
    tempPeCtrl = gx->peCtrl;

    if (gx->cpTexZ && ((tempPeCtrl & 7) != 3)) {
        changePeCtrl = 1;
        SET_REG_FIELD(0, tempPeCtrl, 3, 0, 3);
    }

    if ((clear || ((u32) (tempPeCtrl & 7) == 3)) && ((u32) ((tempPeCtrl >> 6) & 1) == 1)) {
        changePeCtrl = 1;
        SET_REG_FIELD(0, tempPeCtrl, 1, 6, 0);
    }

    if (changePeCtrl) {
        GX_WRITE_RAS_REG(tempPeCtrl);
    }

    GX_WRITE_RAS_REG(gx->cpTexSrc);
    GX_WRITE_RAS_REG(gx->cpTexSize);
    GX_WRITE_RAS_REG(gx->cpTexStride);

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    SET_REG_FIELD(1965, reg, 21, 0, phyAddr >> 5);
    SET_REG_FIELD(1965, reg, 8, 24, 0x4B);
    GX_WRITE_RAS_REG(reg);

    SET_REG_FIELD(1969, gx->cpTex, 1, 11, clear);
    SET_REG_FIELD(1969, gx->cpTex, 1, 14, 0);
    SET_REG_FIELD(1969, gx->cpTex, 8, 24, 0x52);
    GX_WRITE_RAS_REG(gx->cpTex);

    if (clear) {
        GX_WRITE_RAS_REG(gx->zmode);
        GX_WRITE_RAS_REG(gx->cmode0);
    }

    if (changePeCtrl) {
        GX_WRITE_RAS_REG(gx->peCtrl);
    }

    gx->bpSentNot = 0;
}

void GXClearBoundingBox(void) {
    u32 reg;

    CHECK_GXBEGIN(0, "GXClearBoundingBox");
    reg = 0x550003FF;
    GX_WRITE_RAS_REG(reg);
    reg = 0x560003FF;
    GX_WRITE_RAS_REG(reg);
    gx->bpSentNot = 0;
}