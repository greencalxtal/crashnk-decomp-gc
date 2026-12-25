// Engine unit .text 0x800E61A4..0x800E78EC: material/texture setup for the
// GX renderer (9 functions). Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm (several GX helpers carry
// stale-register arguments in m2c's draft that the real ABI drops).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igS8 s8;
typedef igU8 u8;
typedef igF32 f32;

struct M44 {
    f32 m[16];
};
struct M34 {
    f32 m[12];
};
struct Tex;
struct MatObj {
    u8 _00[8];
    s32 count;       // +0x08
    u8 _0C[4];
    M44* mats;       // +0x10
};
struct TexPool {
    u8 _00[0x0C];
    Tex* tex;        // +0x0C
};
struct TexSub {
    u8 _00[0x1C];
    u8 _1C;          // +0x1C
};
struct Tex {
    u8 _00[4];
    s32 format;      // +0x04
    u8 _08[8];
    s32 wrapS;       // +0x10
    s32 wrapT;       // +0x14
    u8 _18[8];
    s32 width;       // +0x20
    s32 height;      // +0x24
    u8 _28[0x0C];
    void* data;      // +0x34
    u8 _38[4];
    s32 mipmap;      // +0x3C
    u8 _40[8];
    s32 mapId;       // +0x48
    u8 texObj[0x20]; // +0x4C
    u8 obj6C[0x1C];  // +0x6C
    s32 field88;     // +0x88
    TexSub* sub;     // +0x8C
    u8 _90[8];
    u32 stamp;       // +0x98
    u8 _9C[5];
    u8 active;       // +0xA1
    s8 slot;         // +0xA2
    u8 _A3;
};
/* Material / texture-stage descriptor. Per-stage parameters are parallel
 * arrays of 16 entries (byte arrays are indexed by 1, word arrays by 4). */
struct Material {
    u8 _000[0x13C];
    TexPool* texPool;      // +0x13C
    s32 texIdx[16];        // +0x140
    u8 _180[0x0C];
    u32 stamp;             // +0x18C
    u32 usedMask;          // +0x190
    u8 _194[9];
    u8 enable[16];         // +0x19D
    u8 _1AD[0x1F4 - 0x1AD];
    s32 genMode[16];       // +0x1F4 (texcoord-gen switch)
    s32 genSrc[16];        // +0x234
    u8 _274[0x2B4 - 0x274];
    s32 count;             // +0x2B4
    s8 colInA[16];         // +0x2B8
    s8 colInB[16];         // +0x2C8
    s8 colInC[16];         // +0x2D8
    s8 colInD[16];         // +0x2E8
    s8 colOpOp[16];        // +0x2F8
    s8 colOpBias[16];      // +0x308
    s8 colOpClamp[16];     // +0x318
    s8 colOpScale[16];     // +0x328
    s8 colOpReg[16];       // +0x338
    s8 indChan[16];        // +0x348
    s8 alphaInA[16];       // +0x358
    s8 alphaInB[16];       // +0x368
    s8 alphaInC[16];       // +0x378
    s8 alphaInD[16];       // +0x388
    s8 alphaOpOp[16];      // +0x398
    s8 alphaOpBias[16];    // +0x3A8
    s8 alphaOpClamp[16];    // +0x3B8
    s8 alphaOpScale[16];    // +0x3C8
    s8 alphaOpReg[16];      // +0x3D8
    u8 _3E8[0x454 - 0x3E8];
    MatObj* matObj;        // +0x454
    MatObj** matObjs;      // +0x458
    u8 _45C[0x4EE - 0x45C];
    u8 flag4EE;            // +0x4EE
    u8 _4EF[0x503 - 0x4EF];
    u8 flag503;            // +0x503
    u8 _504[0x518 - 0x504];
    u32 flags;             // +0x518
    u8 _51C[0x558 - 0x51C];
    u8 flag558;            // +0x558
    u8 _559[0x570 - 0x559];
    u8 indEnable[4];       // +0x570
    u8 _574[0x594 - 0x574];
    s32 indMode[16];       // +0x594
    s32 indBump[16];       // +0x5D4
    s32 indTexIdx[4];      // +0x614
    s32 indCount;          // +0x624
    s8 direct[4][4];       // +0x628
    s8 indCoord[16];       // +0x638
    s8 indMap[16];         // +0x648
    u8 _658[0x698 - 0x658];
    u8 flag698[16];        // +0x698
};
struct TexIdPool {
    u8* ids;               // +0x00: ids[idx] written by fn_800E5598
    u8* values;            // +0x04: values[id]
    u8 _08[4];
    u8 counter;            // +0x0C
    u8 max;                // +0x0D
};

extern "C" {
extern s32 lbl_80212A50;
extern s32 lbl_80212D24[];
extern s32 lbl_80212E64[];
extern s32 lbl_80212E74[];
extern s32 lbl_801E7548[];
extern f32 lbl_801E75D0;
extern f32 lbl_801E75D4;
extern f32 lbl_801E75D8;
extern f32 lbl_801E75DC;
extern f32 lbl_801E75E8;
extern double lbl_801E75E0;
extern s32 lbl_801E75B8[];
extern TexIdPool lbl_8023B6F0;
extern TexIdPool lbl_8023B720;
extern TexIdPool lbl_8023B750;
extern u8 lbl_8023E163;
extern void fn_800E7FD8(Material* self, Tex* tex);
extern u8 fn_800E5598(TexIdPool* pool, s32 idx); // every caller here truncates to u8
extern void fn_800A66FC(M44* m);
extern void fn_800A6E3C(M44* dst, M44* src);
extern void fn_800A67F4(M44* out, M44* a, M44* b);
extern void fn_80191738(s32 a, void* mtx, s32 b);
extern void GXSetIndTexCoordScale(s32 a, s32 b, s32 c);
extern void GXSetIndTexOrder(s32 a, s32 b, s32 map);
extern void GXSetNumIndStages(s32 a);
extern void GXSetNumTexGens(s32 a);
extern void GXLoadTexObj(void* obj, s32 id);
extern void GXLoadTlut(void* obj, s32 slot);
extern void GXSetTevSwapMode(s32 stage, s32 a, s32 b);
extern void GXSetTevSwapModeTable(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 chan);
extern void GXSetNumTevStages(s32 a);
extern void fn_800E790C(void* self, void* a4, void* a5, void* a6, void* a7, void* a8, s32 a9);
extern void GXInitTexObjCI(void* obj, void* data, igU16 width, igU16 height, s32 format,
                           s32 wrapS, s32 wrapT, s32 mipmap, s32 tlut);
extern void GXLoadTexMtxImm(void* mtx, s32 id, s32 normalize);
extern void GXLoadNrmMtxImm(void* mtx, s32 id);
extern void GXSetTexCoordGen2(s32 dst, s32 func, s32 src, s32 mtx, s32 normalize, s32 postmtx);
extern void GXSetTevDirect(s32 stage);
extern void GXSetTevOp(s32 stage, s32 mode);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, s32 clamp, s32 reg);
extern void GXSetTevIndBumpST(s32 stage, s32 a, s32 b);
extern void PSMTXScale(void* mtx, f32 x, f32 y, f32 z);
extern void PSMTXTrans(void* mtx, f32 x, f32 y, f32 z);
extern void PSMTXConcat(void* a, void* b, void* ab);
}

/* Enum-translation tables live in one .data block based at lbl_80212A50. */
#define TBL(off) ((s32*)((char*)&lbl_80212A50 + (off)))

static inline M44* LastMat(MatObj* obj) { return &obj->mats[obj->count - 1]; }

/* 4x4 -> GX 3x4: rows are source columns 0,1,3 (row 2 dropped). */
static inline void To34(M34* dst, M44* src, bool zeroLastCol) {
    dst->m[0] = src->m[0];
    dst->m[1] = src->m[4];
    dst->m[2] = src->m[8];
    dst->m[3] = zeroLastCol ? lbl_801E75D0 : src->m[12];
    dst->m[4] = src->m[1];
    dst->m[5] = src->m[5];
    dst->m[6] = src->m[9];
    dst->m[7] = zeroLastCol ? lbl_801E75D0 : src->m[13];
    dst->m[8] = src->m[3];
    dst->m[9] = src->m[7];
    dst->m[10] = src->m[11];
    dst->m[11] = zeroLastCol ? lbl_801E75D0 : src->m[15];
}

static inline void PatchMat(M44* mat, bool patchRow) {
    mat->m[3] = lbl_801E75D0;
    mat->m[7] = lbl_801E75D0;
    mat->m[11] = lbl_801E75D0;
    mat->m[15] = lbl_801E75DC;
    if (patchRow) {
        mat->m[12] = lbl_801E75D0;
        mat->m[13] = lbl_801E75D0;
        mat->m[14] = lbl_801E75D0;
    }
}

extern "C" void fn_800E6224(Material* self, s32 idx, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_800E62EC(Material* self, s32 idx, s32 a, s32 b);

extern "C" void fn_800E61A4(Material* self) {
    for (s32 i = 0; i < 16; i++)
        fn_800E62EC(self, i, 0, 0);
    for (s32 i = 0; i < 4; i++)
        fn_800E6224(self, i, 0, 1, 2, 3);
}

extern "C" void fn_800E6224(Material* self, s32 idx, s32 a, s32 b, s32 c, s32 d) {
    self->direct[0][idx] = (s8)a;
    self->direct[1][idx] = (s8)b;
    self->direct[2][idx] = (s8)c;
    self->direct[3][idx] = (s8)d;
    self->flags |= 0x80;
}

extern "C" void fn_800E6248(Material* self) {
    for (s32 i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(lbl_80212E64[i], lbl_80212E74[(s8)self->direct[0][i]],
                    lbl_80212E74[(s8)self->direct[1][i]], lbl_80212E74[(s8)self->direct[2][i]],
                    lbl_80212E74[(s8)self->direct[3][i]]);
    }
}

extern "C" void fn_800E62EC(Material* self, s32 idx, s32 a, s32 b) {
    self->indCoord[idx] = (s8)b;
    self->indMap[idx] = (s8)a;
    self->flags |= 0x40;
}

extern "C" void fn_800E6308(Material* self) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (self->enable[i] == 0)
            break;
        s32 ti = self->texIdx[i];
        if (ti != -1) {
            Tex* tex = &self->texPool->tex[ti];
            if (tex->field88 != 0)
                fn_800E7FD8(self, tex);
        }
    }
    self->count = i;

    u32 keptMask = 0;
    u32 usedMask = 0;
    s32 cursor = 0;
    u8 overflow = 0;
    for (s32 j = 0; j < self->count; j++) {
        s32 ti = self->texIdx[j];
        if (ti == -1)
            continue;
        Tex* tex = &self->texPool->tex[ti];
        if (tex->active == 0)
            continue;
        if (tex->sub != 0 && tex->sub->_1C != 0)
            tex->stamp = 0;
        if (tex->stamp == self->stamp) {
            keptMask |= 1u << j;
            usedMask |= 1u << ((u32)(s32)tex->slot & 31);
        } else {
            while (cursor < 20) {
                if ((self->usedMask & (1u << cursor)) == 0) {
                    self->usedMask |= 1u << cursor;
                    usedMask |= 1u << cursor;
                    tex->slot = (s8)cursor;
                    tex->stamp = self->stamp;
                    GXInitTexObjCI(tex->texObj, tex->data, (igU16)tex->width, (igU16)tex->height,
                                   tex->format, lbl_80212D24[tex->wrapS], lbl_80212D24[tex->wrapT],
                                   tex->mipmap != 0, cursor);
                    GXLoadTlut(tex->obj6C, cursor);
                    break;
                }
                cursor++;
            }
            if (cursor >= 20)
                overflow = 1;
        }
    }

    if (overflow != 0) {
        self->stamp++;
        self->usedMask = usedMask;
        s32 cursor2 = 0;
        for (s32 j = 0; j < self->count; j++) {
            s32 ti = self->texIdx[j];
            if (ti == -1)
                continue;
            Tex* tex = &self->texPool->tex[ti];
            if (tex->active == 0)
                continue;
            if ((keptMask & (1u << j)) == 0) {
                while (cursor2 < 20) {
                    if ((self->usedMask & (1u << cursor2)) == 0) {
                        self->usedMask |= 1u << cursor2;
                        tex->slot = (s8)cursor2;
                        GXInitTexObjCI(tex->texObj, tex->data, (igU16)tex->width,
                                       (igU16)tex->height, tex->format, lbl_80212D24[tex->wrapS],
                                       lbl_80212D24[tex->wrapT], tex->mipmap != 0, cursor2);
                        GXLoadTlut(tex->obj6C, cursor2);
                        break;
                    }
                    cursor2++;
                }
            }
            tex->stamp = self->stamp;
        }
    }

    lbl_8023B750.counter = 0;
    for (s32 j = 0; j < self->count; j++) {
        s32 ti = self->texIdx[j];
        if (ti == -1)
            continue;
        Tex* tex = &self->texPool->tex[ti];
        tex->mapId = lbl_8023B750.values[fn_800E5598(&lbl_8023B750, j)];
        GXLoadTexObj(tex->texObj, tex->mapId);
    }

    s32 k;
    for (k = 0; k < 4; k++) {
        if (self->indEnable[k] == 0)
            break;
    }
    self->indCount = k;
    for (s32 j = 0; j < self->indCount; j++) {
        s32 ti = self->indTexIdx[j];
        if (ti == -1)
            continue;
        Tex* tex = &self->texPool->tex[ti];
        tex->mapId = lbl_8023B750.values[fn_800E5598(&lbl_8023B750, j + 16)];
        GXLoadTexObj(tex->texObj, tex->mapId);
    }
}

extern "C" void fn_800E6714(Material* self) {
    u8 hasExtra = 0;
    bool useMatObj = self->flag558 == 0;
    s32 cnt;
    for (cnt = 0; cnt < 16; cnt++) {
        if (self->enable[cnt] == 0)
            break;
    }
    self->count = cnt;
    if (self->flag4EE != 0 && self->count < 16)
        hasExtra = 1;
    lbl_8023B6F0.counter = 0;
    lbl_8023B720.counter = 0;

    if (self->count > 0) {
        for (s32 i = 0; i < self->count; i++) {
            s32 stage = lbl_801E7548[i];
            if (self->enable[i] != 0) {
                GXSetTevSwapMode(stage, TBL(0x414)[self->indMap[i]], TBL(0x414)[self->indCoord[i]]);
                GXSetTevColorOp(stage, TBL(0x318)[self->colOpOp[i]], TBL(0x340)[self->colOpBias[i]],
                                TBL(0x34C)[self->colOpScale[i]], self->colOpClamp[i] != 0,
                                TBL(0x35C)[self->colOpReg[i]]);
                GXSetTevColorIn(stage, TBL(0x36C)[self->colInA[i]], TBL(0x36C)[self->colInB[i]],
                                TBL(0x36C)[self->colInC[i]], TBL(0x36C)[self->colInD[i]]);
                GXSetTevAlphaOp(stage, TBL(0x3D8)[self->alphaOpOp[i]], TBL(0x3E8)[self->alphaOpBias[i]],
                                TBL(0x3F4)[self->alphaOpScale[i]], self->alphaOpClamp[i] != 0,
                                TBL(0x404)[self->alphaOpReg[i]]);
                GXSetTevAlphaIn(stage, TBL(0x3B8)[self->alphaInA[i]], TBL(0x3B8)[self->alphaInB[i]],
                                TBL(0x3B8)[self->alphaInC[i]], TBL(0x3B8)[self->alphaInD[i]]);
                switch (self->indMode[i]) {
                case 0:
                    if ((i != 1 || self->indMode[0] != 4) &&
                        (i < 2 || (self->indMode[i - 1] != 4 && self->indMode[i - 2] != 4)))
                        GXSetTevDirect(stage);
                    break;
                case 4: {
                    struct IndMtx {
                        s32 w[6];
                    };
                    IndMtx indMtx = *(IndMtx*)lbl_801E75B8;
                    fn_80191738(1, &indMtx, *(s8*)&lbl_80212A50);
                    GXSetTevIndBumpST(stage, self->indBump[i], 1);
                    break;
                }
                }
            } else {
                GXSetTevDirect(stage);
            }
        }

        for (s32 pass = 0; pass < 3; pass++) {
            for (s32 i = 0; i < self->count; i++) {
                if (self->enable[i] == 0)
                    continue;
                s32 norm = (self->flag698[i] != 0 && self->flag503 != 0) ? 0 : 1;
                switch (self->genMode[i]) {
                case 0:
                    if (pass == 0) {
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        if (self->flag503 != 0) {
                            s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                            M44 mat;
                            M44 tmp4;
                            M34 dest;
                            fn_800A6E3C(&mat, LastMat(self->matObjs[i]));
                            fn_800A6E3C(&tmp4, &mat);
                            To34(&dest, &tmp4, false);
                            GXLoadTexMtxImm(&dest, map, norm);
                            GXSetTexCoordGen2(coord, norm, TBL(0x434)[self->genSrc[i]], map, 0, 125);
                        } else {
                            GXSetTexCoordGen2(coord, norm, TBL(0x434)[self->genSrc[i]], 60, 0, 125);
                        }
                    }
                    break;
                case 2:
                    if (pass == 0) {
                        M44 mat;
                        M44 tmp4;
                        M34 dest;
                        if (useMatObj)
                            fn_800A6E3C(&mat, LastMat(self->matObj));
                        else
                            fn_800A66FC(&mat);
                        fn_800A6E3C(&tmp4, &mat);
                        To34(&dest, &tmp4, true);
                        M44 scaleM;
                        M44 transM;
                        M44 concatM;
                        PSMTXScale(&scaleM, lbl_801E75D4, lbl_801E75D8, lbl_801E75D0);
                        PSMTXTrans(&transM, lbl_801E75D4, lbl_801E75D4, lbl_801E75DC);
                        PSMTXConcat(&transM, &scaleM, &concatM);
                        s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                        GXLoadTexMtxImm(&dest, map, 0);
                        GXLoadTexMtxImm(&concatM, 64, 0);
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, 0, 1, map, 1, 64);
                    }
                    break;
                case 3:
                    if (pass == 0) {
                        M44 mat;
                        if (useMatObj) {
                            fn_800A6E3C(&mat, LastMat(self->matObj));
                            PatchMat(&mat, true);
                        } else {
                            fn_800A66FC(&mat);
                        }
                        if (self->flag503 != 0) {
                            M44 tmpM;
                            fn_800A6E3C(&tmpM, LastMat(self->matObjs[i]));
                            fn_800A67F4(&mat, &mat, &tmpM);
                        }
                        M44 tmp4;
                        fn_800A6E3C(&tmp4, &mat);
                        M34 dest;
                        To34(&dest, &tmp4, false);
                        s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                        GXLoadTexMtxImm(&dest, map, norm);
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, norm, 1, map, 0, 125);
                    }
                    break;
                case 6:
                    if (pass == 0) {
                        M44 mat;
                        if (useMatObj) {
                            fn_800A6E3C(&mat, LastMat(self->matObj));
                            PatchMat(&mat, true);
                        } else {
                            fn_800A66FC(&mat);
                        }
                        if (self->flag503 != 0) {
                            M44 tmpM;
                            fn_800A6E3C(&tmpM, LastMat(self->matObjs[i]));
                            fn_800A67F4(&mat, &mat, &tmpM);
                        }
                        M44 tmp4;
                        fn_800A6E3C(&tmp4, &mat);
                        M34 dest;
                        To34(&dest, &tmp4, false);
                        M44 scaleM;
                        f32 bumpScale = *(f32*)((char*)&lbl_80212A50 + 4);
                        PSMTXScale(&scaleM, bumpScale, bumpScale, bumpScale);
                        PSMTXConcat(&dest, &scaleM, &dest);
                        s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                        GXLoadTexMtxImm(&dest, map, norm);
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, norm, 2, map, 0, 125);
                    }
                    break;
                case 7:
                    if (pass == 0) {
                        M44 mat;
                        if (useMatObj) {
                            fn_800A6E3C(&mat, LastMat(self->matObj));
                            PatchMat(&mat, true);
                        } else {
                            fn_800A66FC(&mat);
                        }
                        if (self->flag503 != 0) {
                            M44 tmpM;
                            fn_800A6E3C(&tmpM, LastMat(self->matObjs[i]));
                            fn_800A67F4(&mat, &mat, &tmpM);
                        }
                        M44 tmp4;
                        fn_800A6E3C(&tmp4, &mat);
                        M34 dest;
                        To34(&dest, &tmp4, false);
                        M44 scaleM;
                        f32 bumpScale = *(f32*)((char*)&lbl_80212A50 + 4);
                        PSMTXScale(&scaleM, bumpScale, bumpScale, bumpScale);
                        PSMTXConcat(&dest, &scaleM, &dest);
                        s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                        GXLoadTexMtxImm(&dest, map, norm);
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, norm, 3, map, 0, 125);
                    }
                    break;
                case 1:
                    if (pass == 0) {
                        s32 map = lbl_8023B720.values[fn_800E5598(&lbl_8023B720, i)];
                        M44 mat;
                        if (useMatObj) {
                            fn_800A6E3C(&mat, LastMat(self->matObj));
                            PatchMat(&mat, false);
                        } else {
                            fn_800A66FC(&mat);
                        }
                        if (self->flag503 != 0) {
                            M44 tmpM;
                            fn_800A6E3C(&tmpM, LastMat(self->matObjs[i]));
                            fn_800A67F4(&mat, &mat, &tmpM);
                        }
                        M44 tmp4;
                        fn_800A6E3C(&tmp4, &mat);
                        M34 dest;
                        To34(&dest, &tmp4, false);
                        GXLoadTexMtxImm(&dest, map, norm);
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, norm, 0, map, 0, 125);
                    }
                    break;
                case 5:
                    if (pass == 1 && i != 0) {
                        s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, i)];
                        GXSetTexCoordGen2(coord, 2, TBL(0x454)[self->genSrc[i - 1]], 60, 0, 125);
                        M44 mat;
                        M44 tmp4;
                        fn_800A66FC(&mat);
                        fn_800A6E3C(&tmp4, &mat);
                        M34 dest;
                        To34(&dest, &tmp4, true);
                        f32 widthF = tmp4.m[0];
                        s32 ti = self->texIdx[i];
                        if (ti >= 0)
                            widthF = (f32)self->texPool->tex[ti].width;
                        f32 denom = widthF == lbl_801E75D0 ? lbl_801E75E8 : widthF;
                        f32 scale = (f32)(lbl_801E75E0 / (double)denom);
                        M44 scaleM;
                        PSMTXScale(&scaleM, scale, scale, scale);
                        PSMTXConcat(&dest, &scaleM, &dest);
                        GXLoadNrmMtxImm(&dest, 0);
                    }
                    break;
                default:
                    break;
                }
            }
        }

        u8 indUsed = 0;
        for (s32 j = 0; j < 4; j++) {
            if (self->indEnable[j] != 0) {
                indUsed++;
                s32 coord = lbl_8023B6F0.values[fn_800E5598(&lbl_8023B6F0, j + 16)];
                GXSetTexCoordGen2(coord, 0, 4, 60, 0, 125);
                Tex* tex = &self->texPool->tex[self->indTexIdx[j]];
                if (tex->mapId != -1) {
                    GXSetIndTexOrder(j, coord, tex->mapId);
                    GXSetIndTexCoordScale(j, 0, 0);
                }
            }
        }
        GXSetNumIndStages(indUsed);

        u8 hasIndChan = 0;
        for (s32 i = 0; i < self->count; i++) {
            if (self->indChan[i] == 2)
                hasIndChan = 1;
            s32 chan = self->indChan[i] == 2 ? 5 : 4;
            s32 stage = lbl_801E7548[i];
            s32 coord = lbl_8023B6F0.values[lbl_8023B6F0.ids[i]];
            s32 ti = self->texIdx[i];
            if (ti != -1) {
                Tex* tex = &self->texPool->tex[ti];
                GXSetTevOrder(stage, coord, tex->mapId, chan);
            } else {
                GXSetTevOrder(stage, coord, 255, chan);
            }
        }

        if (hasExtra != 0 && hasIndChan == 0 && lbl_8023E163 == 0) {
            s32 stage = lbl_801E7548[self->count];
            GXSetTevDirect(stage);
            GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
            GXSetTevColorIn(stage, 15, 0, 12, 15);
            GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(stage, 7, 7, 7, 0);
            GXSetTevOrder(stage, 255, 255, 5);
            GXSetTevDirect(stage);
            self->count++;
        }
        GXSetNumTexGens(lbl_8023B6F0.counter);
        GXSetNumTevStages(self->count != 0 ? self->count : 1);
    } else {
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 0, 60, 0, 125);
        GXSetTevOrder(0, 255, 255, 4);
        GXSetTevOp(0, 4);
        if (hasExtra != 0) {
            GXSetTevDirect(1);
            GXSetTevOrder(1, 255, 255, 5);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevColorIn(1, 15, 10, 12, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 7, 7, 0);
            GXSetNumTevStages(2);
        } else {
            GXSetNumTevStages(1);
        }
        GXSetNumIndStages(0);
    }
    self->flags &= ~0x40u;
}

extern "C" void fn_800E7888(Material* self, s32 idx, s32 value) {
    if (self->enable[idx] != (u8)value) {
        self->enable[idx] = (u8)value;
        self->flags |= 0x800;
        self->flags |= 0x40;
    }
}

extern "C" s32 fn_800E78BC(Material* self, s32 idx) {
    return self->enable[idx];
}

/* Retail forwards r4-r8 (set by its caller, unset in this function) to
 * fn_800E790C and forces r9 = 1. The extra parameters only name those
 * registers so the values are preserved unchanged. */
extern "C" void fn_800E78C8(void* self, void* a4, void* a5, void* a6, void* a7, void* a8) {
    fn_800E790C(self, a4, a5, a6, a7, a8, 1);
}
