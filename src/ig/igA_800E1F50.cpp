// Engine unit .text 0x800E1F50..0x800E327C: light-entry accessors, the
// light-state accessors, and fn_800E205C, the GX light setup run when
// the state object's 0x100 dirty bit is flushed (see igA_800E327C).
// The state object is the same class as in igA_800E327C/igA_800B461C;
// only the fields touched here are modelled. Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm
// (GXInitLightColor/GXSetChanAmbColor/GXSetChanMatColor read only their first two
// arguments, GXSetNumChans only its first; registers past those are
// leftovers the callees never read).

#include "ig/ig_types.h"

#pragma auto_inline off

struct M44f {
    igF32 m[16];
};

// 88-byte light state owned by the state object at +0x4F0.
struct LightState {
    igU32 word0;      // +0
    igF32 v1[4];      // +4
    igF32 v2[4];      // +20
    igF32 v3[4];      // +36
    igF32 v4[4];      // +52
    igF32 f68;        // +68
    igF32 v5[4];      // +72
};

// One 168-byte light entry: the field at +0x4E8 points at a list whose
// entry array (+12) the accessors index, and the same entry type is
// the element of the global entry stack consumed by fn_800E205C.
struct LightEntry {
    igF32 pos[3];       // +0
    igU8 pad0C[4];
    igF32 diffuse[3];   // +16
    igU8 pad1C[4];
    igF32 specular[3];  // +32
    igU8 pad2C[4];
    igF32 dirA[3];      // +48
    igF32 dirB[3];      // +60
    igU8 pad48[4];
    igF32 f4C;          // +76
    igU8 pad50[4];
    igF32 attn[3];      // +84
    igS32 type;         // +96
    igF32 mtx[16];      // +100
    igU8 padA4;
    igS8 slotDiffuse;   // +165
    igS8 slotSpecular;  // +166
    igU8 padA7;
};

struct EntryList {
    igU8 pad00[12];
    LightEntry* entries;  // +12
};

// Matrix stack as modelled in igA_800E327C (only count is read here).
struct MatrixStack {
    igU8 pad00[8];
    igS32 count;      // +8
    igS32 capacity;   // +0xC
    void* data;       // +0x10
};

// Global entry stack: count at +8, LightEntry** array at +0x10.
struct EntryStack {
    igU8 pad00[8];
    igS32 count;          // +8
    igU8 pad0C[4];
    LightEntry** data;    // +0x10
};

struct LightObj {
    igU8 pad00[64];
};

struct State {
    igU8 pad000[0x440];
    igS32 f440;                  // +0x440: combined light mask
    igU8 pad444[0x450 - 0x444];
    MatrixStack* stack0;         // +0x450
    MatrixStack* stack1;         // +0x454
    MatrixStack** stacks;        // +0x458
    igU8 pad45C[0x4E8 - 0x45C];
    EntryList* entryList;        // +0x4E8
    igU8 f4EC;                   // +0x4EC
    igU8 f4ED;                   // +0x4ED
    igU8 f4EE;                   // +0x4EE
    igU8 pad4EF;
    LightState* light;           // +0x4F0
    igS32 lightMode;             // +0x4F4
    igU8 pad4F8[0x518 - 0x4F8];
    igU32 dirty;                 // +0x518
};

// The global instance the light setup reads its entries and light
// objects from.
struct GlobalLightState {
    igU8 pad000[0x230];
    EntryStack* entryStack;      // +0x230
    LightObj lights[8];          // +0x234
    igU32 flag434;               // +0x434
    igS8 flag438;                // +0x438
    igU8 flag439;                // +0x439
    igS8 flag43A;                // +0x43A
    igU8 flag43B;                // +0x43B
    igS8 flag43C;                // +0x43C
};

// Allocator the setup draws light-object slots from.
struct SlotCtx {
    igU8* writeTable;  // +0: filled by fn_800E5598
    igU8* table;       // +4: slot -> GXLightID byte, read here
    igU8 pad08[4];
    igU8 used;         // +12
    igU8 max;          // +13
    igU8 pad0E[2];
};

struct Vec4 {
    igF32 v[4];
};

extern "C" {
extern igF32 lbl_801E74A4;  // 1.0f
extern igF32 lbl_801E74A8;  // 0.0f
extern igU32 lbl_801E74B0;  // 0xFFFFFFFF
extern igU32 lbl_801E74B4;  // 0
extern igU32 lbl_801E74B8;  // 0xFFFFFFFF
extern igF32 lbl_801E74BC;  // 200000.0f
extern igF32 lbl_801E74C0;  // 90.0f
extern igF64 lbl_801E74C8;  // 0.5
extern igF32 lbl_801E74D0;  // 255.0f
extern igF64 lbl_801E74D8;  // 255.0
extern igF32 lbl_801E74E0;  // 0.5f

extern GlobalLightState lbl_8023B088;
extern SlotCtx lbl_8023B774;
extern M44f lbl_8023B278;

extern void GXInitLightAttn(void* lt, igF32 a0, igF32 a1, igF32 a2, igF32 k0, igF32 k1, igF32 k2);
extern void GXInitLightDir(void* lt, igF32 nx, igF32 ny, igF32 nz);
extern void GXInitLightSpot(void* lt, igF32 cutoff, igS32 spot);
extern void GXInitSpecularDir(void* lt, igF32 nx, igF32 ny, igF32 nz);
extern void GXLoadLightObjImm(void* lt, igU32 light);

extern void fn_800281F0(MatrixStack* stack, igS32 count, igS32 size);
extern void fn_800A66FC(M44f* m);
extern void fn_800AD880(igF32* out, igF32* a, igF32* m);
extern void fn_800AD8E4(igF32* out, igF32* a, igF32* m);
extern igS8 fn_800E5598(SlotCtx* ctx, igS32 index);
extern void GXInitLightAttnK(void* lt, igF32 x, igF32 y, igF32 z);
extern void GXInitLightPos(void* lt, igF32 x, igF32 y, igF32 z);
extern void GXInitLightColor(void* lt, void* color);
extern void GXSetChanAmbColor(igS32 stage, void* color);
extern void GXSetChanMatColor(igS32 stage, void* color);
extern void GXSetNumChans(igS32 stage);
extern void GXSetChanCtrl(igS32 stage, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f);
}

static inline LightEntry* entryAt(State* self, igS32 index) {
    return &self->entryList->entries[index];
}

// col = 255 * x truncated to a byte, with x clamped to at most 1.
static inline igU8 clamp1Byte(igF32 x) {
    if (x >= 1.0f) {
        x = 1.0f;
    }
    return (igU8)(igS32)(255.0f * x);
}

// col = 255 * x truncated to a byte, with the product clamped to 255.
static inline igU8 clamp255Byte(igF32 x) {
    igF32 y = 255.0f * x;
    if (y > 255.0f) {
        y = 255.0f;
    }
    return (igU8)(igS32)y;
}

extern "C" void fn_800E1F50(State* self, igS32 index, igF32* out) {
    LightEntry* entry = entryAt(self, index);
    if (entry->type == 0) {
        out[0] = -entry->dirA[0];
        out[1] = -entry->dirA[1];
        out[2] = -entry->dirA[2];
        return;
    }
    out[0] = entry->dirA[0];
    out[1] = entry->dirA[1];
    out[2] = entry->dirA[2];
}

extern "C" igF32 fn_800E1FB0(void) {
    return lbl_801E74A8;
}

extern "C" void fn_800E1FBC(State* self, igS32 index, igF32* out) {
    LightEntry* entry = entryAt(self, index);
    out[0] = entry->attn[0];
    out[1] = entry->attn[1];
    out[2] = entry->attn[2];
}

extern "C" igF32 fn_800E1FE8(State* self, igS32 index) {
    return entryAt(self, index)->f4C;
}

extern "C" void fn_800E2000(State* self, Vec4* src) {
    self->light->v5[0] = src->v[0];
    self->light->v5[1] = src->v[1];
    self->light->v5[2] = src->v[2];
    self->light->v5[3] = src->v[3];
    self->dirty |= 0x100;
}

extern "C" void fn_800E2034(State* self, Vec4* out) {
    LightState* light = self->light;
    igF32 a = light->v5[0];
    igF32 b = light->v5[1];
    igF32 c = light->v5[2];
    igF32 d = light->v5[3];
    out->v[0] = a;
    out->v[1] = b;
    out->v[2] = c;
    out->v[3] = d;
}

extern "C" void fn_800E205C(State* self) {
    igS32 diffuseMask;
    igS32 specularMask;
    igU8 hasSpecular;
    igF32 ambR, ambG, ambB;
    igU32 white;

    diffuseMask = 0;
    specularMask = 0;
    hasSpecular = 0;
    self->dirty &= ~0x100U;
    if (self->f4EC != 0) {
        LightState* light = self->light;
        igS32 mode = self->lightMode;
        igU8 transformDiffuse = 1;
        igS32 i;
        igU8 colour[4];

        ambR = light->v2[0] * light->v5[0] + light->v3[0];
        ambG = light->v2[1] * light->v5[1] + light->v3[1];
        ambB = light->v2[2] * light->v5[2] + light->v3[2];

        if (mode == 2 || mode == 3) {
            transformDiffuse = 0;
        } else if (mode == 4) {
            if (lbl_8023B088.flag438 == 0) {
                lbl_8023B088.flag434 = 1;
                lbl_8023B088.flag438 = 1;
            }
            if (lbl_8023B088.flag434 != 0) {
                lbl_8023B088.flag434 = 0;
            }
        }

        lbl_8023B774.used = 0;
        for (i = 0; i < lbl_8023B088.entryStack->count; i++) {
            LightEntry* entry = lbl_8023B088.entryStack->data[i];
            igF32 diffR, diffG, diffB;
            igF32 specR, specG, specB;
            igU8 useDiffuse = 0;
            igU8 useSpecular = 0;
            igF32 vec[3];
            igF32 outVec[3];

            ambR += entry->pos[0] * light->v2[0];
            ambG += entry->pos[1] * light->v2[1];
            ambB += entry->pos[2] * light->v2[2];

            if (transformDiffuse != 0) {
                diffR = entry->diffuse[0] * light->v1[0];
                diffG = entry->diffuse[1] * light->v1[1];
                diffB = entry->diffuse[2] * light->v1[2];
            } else {
                diffR = entry->diffuse[0];
                diffG = entry->diffuse[1];
                diffB = entry->diffuse[2];
            }
            if (diffR != 0.0f || diffG != 0.0f || diffB != 0.0f) {
                useDiffuse = 1;
                entry->slotDiffuse = fn_800E5598(&lbl_8023B774, i);
                if (entry->slotDiffuse < 0) {
                    useDiffuse = 0;
                }
            }

            specR = 0.0f;
            specG = 0.0f;
            specB = 0.0f;
            if (self->f4ED != 0) {
                specR = entry->specular[0] * light->v4[0];
                specG = entry->specular[1] * light->v4[1];
                specB = entry->specular[2] * light->v4[2];
                if (specR != 0.0f || specG != 0.0f || specB != 0.0f) {
                    useSpecular = 1;
                    entry->slotSpecular = fn_800E5598(&lbl_8023B774, i);
                    if (entry->slotSpecular < 0) {
                        useSpecular = 0;
                    }
                }
            }

            if (useDiffuse != 0) {
                LightObj* lt = &lbl_8023B088.lights[entry->slotDiffuse];
                diffuseMask |= lbl_8023B774.table[(igS32)entry->slotDiffuse];
                switch (entry->type) {
                case 0:
                    vec[0] = entry->dirA[0];
                    vec[1] = entry->dirA[1];
                    vec[2] = entry->dirA[2];
                    fn_800AD880(outVec, vec, entry->mtx);
                    outVec[0] *= lbl_801E74BC;
                    outVec[1] *= lbl_801E74BC;
                    outVec[2] *= lbl_801E74BC;
                    GXInitLightPos(lt, outVec[0], outVec[1], outVec[2]);
                    GXInitLightAttn(lt, lbl_801E74A8, lbl_801E74A4, lbl_801E74A4,
                                    lbl_801E74A8, lbl_801E74A4, lbl_801E74A4);
                    break;
                case 1:
                    vec[0] = entry->dirB[0];
                    vec[1] = entry->dirB[1];
                    vec[2] = entry->dirB[2];
                    fn_800AD8E4(outVec, vec, entry->mtx);
                    GXInitLightPos(lt, outVec[0], outVec[1], outVec[2]);
                    GXInitLightSpot(lt, lbl_801E74C0, 3);
                    GXInitLightAttn(lt, lbl_801E74A8, lbl_801E74A4, lbl_801E74A4,
                                    entry->attn[0], entry->attn[1], entry->attn[2]);
                    break;
                case 2:
                    vec[0] = entry->dirB[0];
                    vec[1] = entry->dirB[1];
                    vec[2] = entry->dirB[2];
                    fn_800AD8E4(outVec, vec, entry->mtx);
                    GXInitLightPos(lt, outVec[0], outVec[1], outVec[2]);
                    vec[0] = entry->dirA[0];
                    vec[1] = entry->dirA[1];
                    vec[2] = entry->dirA[2];
                    fn_800AD880(outVec, vec, entry->mtx);
                    GXInitLightDir(lt, outVec[0], outVec[1], outVec[2]);
                    GXInitLightSpot(lt, (igF32)(lbl_801E74C8 * (igF64)entry->f4C), 3);
                    GXInitLightAttnK(lt, entry->attn[0], entry->attn[1], entry->attn[2]);
                    break;
                }
                colour[0] = clamp255Byte(diffR);
                colour[1] = clamp255Byte(diffG);
                colour[2] = clamp255Byte(diffB);
                colour[3] = clamp255Byte(light->v1[3]);
                GXInitLightColor(lt, colour);
                GXLoadLightObjImm(lt, lbl_8023B774.table[(igS32)entry->slotDiffuse]);
            }

            if (useSpecular != 0) {
                LightObj* lt = &lbl_8023B088.lights[entry->slotSpecular];
                igF32 half;

                hasSpecular = 1;
                specularMask |= lbl_8023B774.table[(igS32)entry->slotSpecular];
                half = light->f68 * lbl_801E74E0;
                switch (entry->type) {
                case 0:
                    vec[0] = entry->dirA[0];
                    vec[1] = entry->dirA[1];
                    vec[2] = entry->dirA[2];
                    fn_800AD880(outVec, vec, entry->mtx);
                    GXInitSpecularDir(lt, -outVec[0], -outVec[1], -outVec[2]);
                    GXInitLightAttn(lt, lbl_801E74A8, lbl_801E74A8, lbl_801E74A4,
                                    half, lbl_801E74A8, lbl_801E74A4 - half);
                    break;
                case 1:
                    if (lbl_8023B088.flag43A == 0) {
                        lbl_8023B088.flag439 = 0;
                        lbl_8023B088.flag43A = 1;
                    }
                    if (lbl_8023B088.flag439 == 0) {
                        lbl_8023B088.flag439 = 1;
                    }
                    vec[0] = entry->dirB[0];
                    vec[1] = entry->dirB[1];
                    vec[2] = entry->dirB[2];
                    fn_800AD8E4(outVec, vec, entry->mtx);
                    GXInitLightAttn(lt, lbl_801E74A8, lbl_801E74A8, lbl_801E74A4,
                                    half, lbl_801E74A8, lbl_801E74A4 - half);
                    GXInitSpecularDir(lt, -outVec[0], -outVec[1], -outVec[2]);
                    break;
                case 2:
                    if (lbl_8023B088.flag43C == 0) {
                        lbl_8023B088.flag43B = 0;
                        lbl_8023B088.flag43C = 1;
                    }
                    if (lbl_8023B088.flag43B == 0) {
                        lbl_8023B088.flag43B = 1;
                    }
                    vec[0] = entry->dirB[0];
                    vec[1] = entry->dirB[1];
                    vec[2] = entry->dirB[2];
                    fn_800AD8E4(outVec, vec, entry->mtx);
                    GXInitLightAttn(lt, lbl_801E74A8, lbl_801E74A8, lbl_801E74A4,
                                    half, lbl_801E74A8, lbl_801E74A4 - half);
                    GXInitSpecularDir(lt, -outVec[0], -outVec[1], -outVec[2]);
                    break;
                }
                colour[0] = clamp255Byte(specR);
                colour[1] = clamp255Byte(specG);
                colour[2] = clamp255Byte(specB);
                colour[3] = clamp255Byte(light->v1[3]);
                GXInitLightColor(lt, colour);
                GXLoadLightObjImm(lt, lbl_8023B774.table[(igS32)entry->slotSpecular]);
            }
        }

        if (hasSpecular != self->f4EE) {
            self->f4EE = hasSpecular;
            self->dirty |= 0x40;
        }

        colour[0] = clamp1Byte(ambR);
        colour[1] = clamp1Byte(ambG);
        colour[2] = clamp1Byte(ambB);
        colour[3] = clamp1Byte(light->v1[3]);
        GXSetChanAmbColor(0, colour);

        // Retail computes the v1 bytes into the colour buffer here,
        // then passes the 0xFFFFFFFF word instead; the bytes are
        // overwritten again below, so only the white word is observed.
        colour[0] = clamp1Byte(light->v1[0]);
        colour[1] = clamp1Byte(light->v1[1]);
        colour[2] = clamp1Byte(light->v1[2]);
        colour[3] = 0;
        white = lbl_801E74B0;
        GXSetChanMatColor(0, &white);

        colour[0] = 0;
        colour[1] = 0;
        colour[2] = 0;
        colour[3] = clamp1Byte(light->v1[3]);
        GXSetChanAmbColor(2, colour);
        GXSetChanMatColor(2, colour);
        GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
        GXSetChanCtrl(3, 0, 0, 0, 0, 2, 2);

        switch (mode) {
        case 0:
            GXSetChanCtrl(0, 1, 0, 0, diffuseMask, 2, 1);
            break;
        case 1:
            GXSetChanCtrl(0, 1, 1, 0, diffuseMask, 2, 1);
            break;
        case 2:
            GXSetChanCtrl(0, 1, 0, 1, diffuseMask, 2, 1);
            break;
        case 3:
            GXSetChanCtrl(0, 1, 0, 1, diffuseMask, 2, 1);
            break;
        case 5:
            GXSetChanCtrl(0, 1, 1, 0, diffuseMask, 2, 1);
            break;
        }

        if (hasSpecular != 0) {
            igU32 zero = lbl_801E74B4;
            GXSetChanAmbColor(5, &zero);
            white = lbl_801E74B0;
            GXSetChanMatColor(5, &white);
            GXSetChanCtrl(3, 0, 0, 0, 0, 2, 2);
            GXSetChanCtrl(1, 1, 0, 0, specularMask, 2, 0);
            GXSetNumChans(2);
        } else {
            GXSetNumChans(1);
        }
        self->f440 = diffuseMask | specularMask;
        return;
    }

    self->f440 = 0;
    white = lbl_801E74B8;
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetChanAmbColor(4, &white);
    GXSetChanMatColor(4, &white);
    GXSetChanCtrl(5, 0, 1, 1, 0, 0, 2);
    GXSetChanAmbColor(5, &white);
    GXSetChanMatColor(5, &white);
    self->f440 = 0;
    if (self->f4EE != 0) {
        self->f4EE = 0;
        self->dirty |= 0x40;
    }
}

extern "C" void fn_800E2E8C(LightState* light) {
    igF32 zero = lbl_801E74A8;
    light->v1[0] = zero;
    light->v1[1] = zero;
    light->v1[2] = zero;
    light->v1[3] = zero;
    light->v2[0] = zero;
    light->v2[1] = zero;
    light->v2[2] = zero;
    light->v2[3] = zero;
    light->v3[0] = zero;
    light->v3[1] = zero;
    light->v3[2] = zero;
    light->v3[3] = zero;
    light->v4[0] = zero;
    light->v4[1] = zero;
    light->v4[2] = zero;
    light->v4[3] = zero;
    light->f68 = zero;
    light->word0 = 0;
}

extern "C" void fn_800E2EE4(State* self, Vec4* src) {
    self->light->v1[0] = src->v[0];
    self->light->v1[1] = src->v[1];
    self->light->v1[2] = src->v[2];
    self->light->v1[3] = src->v[3];
    self->dirty |= 0x200;
}

extern "C" void fn_800E2F24(State* self, Vec4* out) {
    LightState* light = self->light;
    igF32 a = light->v1[0];
    igF32 b = light->v1[1];
    igF32 c = light->v1[2];
    igF32 d = light->v1[3];
    out->v[0] = a;
    out->v[1] = b;
    out->v[2] = c;
    out->v[3] = d;
}

extern "C" void fn_800E2F4C(State* self, Vec4* src) {
    self->light->v2[0] = src->v[0];
    self->light->v2[1] = src->v[1];
    self->light->v2[2] = src->v[2];
    self->light->v2[3] = src->v[3];
    self->dirty |= 0x200;
}

extern "C" void fn_800E2F8C(State* self, Vec4* out) {
    LightState* light = self->light;
    igF32 a = light->v2[0];
    igF32 b = light->v2[1];
    igF32 c = light->v2[2];
    igF32 d = light->v2[3];
    out->v[0] = a;
    out->v[1] = b;
    out->v[2] = c;
    out->v[3] = d;
}

extern "C" void fn_800E2FB4(State* self, Vec4* src) {
    self->light->v3[0] = src->v[0];
    self->light->v3[1] = src->v[1];
    self->light->v3[2] = src->v[2];
    self->light->v3[3] = src->v[3];
    self->dirty |= 0x200;
}

extern "C" void fn_800E2FF4(State* self, Vec4* out) {
    LightState* light = self->light;
    igF32 a = light->v3[0];
    igF32 b = light->v3[1];
    igF32 c = light->v3[2];
    igF32 d = light->v3[3];
    out->v[0] = a;
    out->v[1] = b;
    out->v[2] = c;
    out->v[3] = d;
}

extern "C" void fn_800E301C(State* self, Vec4* src) {
    self->light->v4[0] = src->v[0];
    self->light->v4[1] = src->v[1];
    self->light->v4[2] = src->v[2];
    self->light->v4[3] = src->v[3];
    self->dirty |= 0x200;
}

extern "C" void fn_800E305C(State* self, Vec4* out) {
    LightState* light = self->light;
    igF32 a = light->v4[0];
    igF32 b = light->v4[1];
    igF32 c = light->v4[2];
    igF32 d = light->v4[3];
    out->v[0] = a;
    out->v[1] = b;
    out->v[2] = c;
    out->v[3] = d;
}

// The float arrives in f1 (first float argument).
extern "C" void fn_800E3084(State* self, igF32 value) {
    self->light->f68 = value;
    self->dirty |= 0x200;
}

extern "C" igF32 fn_800E309C(State* self) {
    return self->light->f68;
}

extern "C" void fn_800E30A8(State* self, Vec4* a, Vec4* b, Vec4* c, Vec4* d, igF32 value) {
    self->light->v1[0] = b->v[0];
    self->light->v1[1] = b->v[1];
    self->light->v1[2] = b->v[2];
    self->light->v1[3] = b->v[3];
    self->light->v2[0] = a->v[0];
    self->light->v2[1] = a->v[1];
    self->light->v2[2] = a->v[2];
    self->light->v2[3] = a->v[3];
    self->light->v3[0] = d->v[0];
    self->light->v3[1] = d->v[1];
    self->light->v3[2] = d->v[2];
    self->light->v3[3] = d->v[3];
    self->light->v4[0] = c->v[0];
    self->light->v4[1] = c->v[1];
    self->light->v4[2] = c->v[2];
    self->light->v4[3] = c->v[3];
    self->light->f68 = value;
    self->dirty |= 0x200;
}

extern "C" void fn_800E3180(State* self, igS32 value) {
    self->lightMode = value;
}

extern "C" igS32 fn_800E3188(State* self) {
    return self->lightMode;
}

extern "C" void fn_800E3190(State* self) {
    self->dirty &= ~0x200U;
    self->dirty |= 0x100;
}

extern "C" void fn_800E31AC(void) {
    fn_800A66FC(&lbl_8023B278);
}

static inline void ensureCapacity(MatrixStack* stack, igS32 count) {
    if (count >= stack->count) {
        fn_800281F0(stack, count, 64);
    }
}

extern "C" void fn_800E31D4(State* self, igS32 index, igS32 count) {
    switch (index) {
    case 0:
        ensureCapacity(self->stack0, count);
        break;
    case 1:
        ensureCapacity(self->stack1, count);
        break;
    default:
        if (index >= 2 && index < 10) {
            ensureCapacity(self->stacks[index - 2], count);
        }
        break;
    }
}
