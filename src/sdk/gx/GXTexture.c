// Dolphin SDK: GXTexture (partial carve).
// Source: doldecomp/dolsdk2001 src/gx/GXTexture.c for GXInitTlutRegion,
//     GXInvalidateTexAll, GXSetTexRegionCallback and
//     GXSetTlutRegionCallback. __SetSURegs is the 2003-drop form
//     reconstructed from the retail disassembly (10-bit SU/TS scale
//     fields; the same drop's __GXSetSUTexRegs tests tevTcEnab).
//
// Adapted for Crash Nitro Kart (GCNE7D): only 0x80191170..0x801912E0 is in
//     this carve; DEBUG verification is compiled out.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Verified: .text 0x80191170..0x801912E0.
// Data: none of its own (all state lives in the GXData object behind `gx`).
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

void __GXFlushTextureState(void);

// GXTlutObj internal data
typedef struct __GXTlutObjInt_struct {
    u32 tlut;
    u32 loadTlut0;
    u16 numEntries;
} __GXTlutObjInt;

// GXTlutRegion internal data
typedef struct __GXTlutRegionInt_struct {
    u32 loadTlut1;
    __GXTlutObjInt tlutObj;
} __GXTlutRegionInt;

typedef GXTlutRegion* (*GXTlutRegionCallback)(u32);

void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size) {
    __GXTlutRegionInt* t = (__GXTlutRegionInt*)region;

    t->loadTlut1 = 0;
    tmem_addr -= 0x80000;
    SET_REG_FIELD(0, t->loadTlut1, 10, 0, tmem_addr >> 9);
    SET_REG_FIELD(0, t->loadTlut1, 11, 10, tlut_size);
    SET_REG_FIELD(0, t->loadTlut1, 8, 24, 0x65);
}

void GXInvalidateTexAll(void) {
    u32 reg0;
    u32 reg1;

    CHECK_GXBEGIN(0, "GXInvalidateTexAll");
    reg0 = 0x66001000;
    reg1 = 0x66001100;
    __GXFlushTextureState();
    GX_WRITE_RAS_REG(reg0);
    GX_WRITE_RAS_REG(reg1);
    __GXFlushTextureState();
}

GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f) {
    GXTexRegionCallback oldcb = (GXTexRegionCallback)gx->texRegionCallback;

    gx->texRegionCallback = (GXTexRegion* (*)(GXTexObj*, GXTexMapID))f;
    return oldcb;
}

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f) {
    GXTlutRegionCallback oldcb = (GXTlutRegionCallback)gx->tlutRegionCallback;

    gx->tlutRegionCallback = f;
    return oldcb;
}

void __SetSURegs(u32 tmap, u32 tcoord) {
    u32 w;
    u32 h;
    u8 s_bias;
    u8 t_bias;

    w = GET_REG_FIELD(gx->tImage0[tmap], 10, 0);
    h = GET_REG_FIELD(gx->tImage0[tmap], 10, 10);
    SET_REG_FIELD(0, gx->suTs0[tcoord], 16, 0, w);
    SET_REG_FIELD(0, gx->suTs1[tcoord], 16, 0, h);
    s_bias = GET_REG_FIELD(gx->tMode0[tmap], 2, 0) == 1;
    t_bias = GET_REG_FIELD(gx->tMode0[tmap], 2, 2) == 1;
    SET_REG_FIELD(0, gx->suTs0[tcoord], 1, 16, s_bias);
    SET_REG_FIELD(0, gx->suTs1[tcoord], 1, 16, t_bias);
    GX_WRITE_RAS_REG(gx->suTs0[tcoord]);
    GX_WRITE_RAS_REG(gx->suTs1[tcoord]);
    gx->bpSentNot = 0;
}
