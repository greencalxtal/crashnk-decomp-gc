// Dolphin SDK GX, DOL unit .text 0x8018C064-0x8018C8D0 (CNK, GCNE7D): GXInit.
// Source: doldecomp/dolsdk2004 src/gx/GXInit.c, checked against the retail asm.
// Separate from sdk/gx/GXInit.c so that __GXInitGX there stays byte-matched.
// Equivalent, not matched: retail pools gxData and FifoObj and keeps a ctr
// loop for the vertex-format registers.

extern "C" {
#include <dolphin/base/PPCArch.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

extern GXData gxData;
// FIFO object at 0x8025E8E8 (unnamed in symbols.txt), right after gxData.
#define FifoObj (*(GXFifoObj*)(&gxData + 1))
extern const char* __GXVersion;
extern u16* __memReg;
void __GXFifoInit(void);
void __GXSetTmemConfig(s32 config);
void __GXInitGX(void);
void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size);

static inline void EnableWriteGatherPipe(void) {
    u32 hid2 = PPCMfhid2();
    PPCMtwpar(0x0C008000);
    hid2 |= 0x40000000;
    PPCMthid2(hid2);
}

GXFifoObj* GXInit(void* base, u32 size) {
    u32 i;
    u32 reg;
    u32 freqBase;

    OSRegisterVersion(__GXVersion);
    gx->inDispList = GX_FALSE;
    gx->dlSaveContext = GX_TRUE;
    gx->tcsManEnab = GX_FALSE;
    gx->tevTcEnab = GX_FALSE;
    GXSetMisc(GX_MT_XF_FLUSH, 0);
    __cpReg = (u16*)OSPhysicalToUncached(0x0C000000);
    __piReg = (u32*)OSPhysicalToUncached(0x0C003000);
    __peReg = (u16*)OSPhysicalToUncached(0x0C001000);
    __memReg = (u16*)OSPhysicalToUncached(0x0C004000);
    __GXFifoInit();
    GXInitFifoBase(&FifoObj, base, size);
    GXSetCPUFifo(&FifoObj);
    GXSetGPFifo(&FifoObj);
    __GXPEInit();
    EnableWriteGatherPipe();

    gx->genMode = 0;
    SET_REG_FIELD(0, gx->genMode, 8, 24, 0);
    gx->bpMask = 255;
    SET_REG_FIELD(0, gx->bpMask, 8, 24, 0x0F);
    gx->lpSize = 0;
    SET_REG_FIELD(0, gx->lpSize, 8, 24, 0x22);
    for (i = 0; i < 16; i++) {
        gx->tevc[i] = 0;
        gx->teva[i] = 0;
        gx->tref[i / 2] = 0;
        gx->texmapId[i] = GX_TEXMAP_NULL;
        SET_REG_FIELD(0, gx->tevc[i], 8, 24, 0xC0 + i * 2);
        SET_REG_FIELD(0, gx->teva[i], 8, 24, 0xC1 + i * 2);
        SET_REG_FIELD(0, gx->tevKsel[i / 2], 8, 24, 0xF6 + i / 2);
        SET_REG_FIELD(0, gx->tref[i / 2], 8, 24, 0x28 + i / 2);
    }
    gx->iref = 0;
    SET_REG_FIELD(0, gx->iref, 8, 24, 0x27);
    for (i = 0; i < 8; i++) {
        gx->suTs0[i] = 0;
        gx->suTs1[i] = 0;
        SET_REG_FIELD(0, gx->suTs0[i], 8, 24, 0x30 + i * 2);
        SET_REG_FIELD(0, gx->suTs1[i], 8, 24, 0x31 + i * 2);
    }
    SET_REG_FIELD(0, gx->suScis0, 8, 24, 0x20);
    SET_REG_FIELD(0, gx->suScis1, 8, 24, 0x21);
    SET_REG_FIELD(0, gx->cmode0, 8, 24, 0x41);
    SET_REG_FIELD(0, gx->cmode1, 8, 24, 0x42);
    SET_REG_FIELD(0, gx->zmode, 8, 24, 0x40);
    SET_REG_FIELD(0, gx->peCtrl, 8, 24, 0x43);
    SET_REG_FIELD(0, gx->cpTex, 2, 7, 0);
    gx->dirtyState = 0;
    gx->dirtyVAT = GX_FALSE;

    freqBase = OS_BUS_CLOCK / 500;
    __GXFlushTextureState();
    reg = (freqBase >> 11) | 0x400 | 0x69000000;
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(reg);
    __GXFlushTextureState();
    reg = (freqBase / 0x1080) | 0x200 | 0x46000000;
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(reg);

    for (i = GX_VTXFMT0; i < GX_MAX_VTXFMT; i++) {
        SET_REG_FIELD(0, gx->vatA[i], 1, 30, 1);
        SET_REG_FIELD(0, gx->vatB[i], 1, 31, 1);
        GX_WRITE_U8(0x8);
        GX_WRITE_U8(i | 0x80);
        GX_WRITE_U32(gx->vatB[i]);
    }

    GX_WRITE_XF_REG(0, 0x3F);
    GX_WRITE_XF_REG(0x12, 1);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x5800000F);

    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(&gx->TexRegions[i], GX_FALSE, i * 0x8000, GX_TEXCACHE_32K,
                             0x80000 + i * 0x8000, GX_TEXCACHE_32K);
    }
    for (i = 0; i < 4; i++) {
        GXInitTexCacheRegion(&gx->TexRegionsCI[i], GX_FALSE, (i * 2 + 8) * 0x8000,
                             GX_TEXCACHE_32K, (i * 2 + 9) * 0x8000, GX_TEXCACHE_32K);
    }
    for (i = 0; i < 16; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i], 0xC0000 + i * 0x2000, GX_TLUT_256);
    }
    for (i = 0; i < 4; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i + 16], 0xE0000 + i * 0x8000, GX_TLUT_1K);
    }

    __cpReg[3] = 0;
    SET_REG_FIELD(0, gx->perfSel, 4, 4, 0);
    GX_WRITE_U8(0x8);
    GX_WRITE_U8(0x20);
    GX_WRITE_U32(gx->perfSel);
    GX_WRITE_XF_REG(6, 0);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x23000000);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x24000000);
    GX_WRITE_U8(0x61);
    GX_WRITE_U32(0x67000000);
    __GXSetTmemConfig(0);
    __GXInitGX();
    return &FifoObj;
}

} // extern "C"
