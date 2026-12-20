// Dolphin SDK: GXLight immediate-load part (partial carve).
// Source: doldecomp/dolsdk2004 src/gx/GXLight.c (CC0-style SDK source),
//     GXLoadLightObjImm written in the dolsdk2001 sequential-write
//     form (WRITE_SOME_LIGHT_REG1/2 expanded) instead of the 2004
//     PushLight inline-asm helper: same FIFO word sequence, but
//     MWCC emits scalar lfs/stfs pairs rather than the retail
//     psq_l/psq_st pairs, so this unit is Equivalent, not Matching
//     (see docs/EQUIVALENT.md).
//
// Adapted for Crash Nitro Kart (GCNE7D): this carve is
//     GXLoadLightObjImm (0x80190390..0x8019040C), split out of
//     GXLight.c between GXInitLightColor and GXSetChanAmbColor.
//
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
// Data: none of its own.
//
#include <dolphin/gx.h>
#include <dolphin/os.h>

#include <dolphin/gx/__gx.h>

// GXLightObj private data
typedef struct {
    u32 reserved[3];
    u32 Color;
    f32 a[3];
    f32 k[3];
    f32 lpos[3];
    f32 ldir[3];
} __GXLightObjInt_struct;

void GXLoadLightObjImm(GXLightObj* lt_obj, GXLightID light) {
    u32 addr;
    u32 idx;
    __GXLightObjInt_struct* obj;

    ASSERTMSGLINE(0, lt_obj != NULL, "Light Object Pointer is null");
    obj = (__GXLightObjInt_struct*)lt_obj;
    CHECK_GXBEGIN(0, "GXLoadLightObjImm");

    idx = 31 - __cntlzw(light);

    ASSERTMSGLINE(0, idx < 8, "GXLoadLightObjImm: Invalid Light Id");
    idx &= 7;

    addr = idx * 0x10 + 0x600;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | 0xF0000);

    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(obj->Color);
    GX_WRITE_F32(obj->a[0]);
    GX_WRITE_F32(obj->a[1]);
    GX_WRITE_F32(obj->a[2]);
    GX_WRITE_F32(obj->k[0]);
    GX_WRITE_F32(obj->k[1]);
    GX_WRITE_F32(obj->k[2]);
    GX_WRITE_F32(obj->lpos[0]);
    GX_WRITE_F32(obj->lpos[1]);
    GX_WRITE_F32(obj->lpos[2]);
    GX_WRITE_F32(obj->ldir[0]);
    GX_WRITE_F32(obj->ldir[1]);
    GX_WRITE_F32(obj->ldir[2]);

    gx->bpSentNot = 1;
}
