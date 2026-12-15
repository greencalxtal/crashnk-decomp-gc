// Engine unit .text 0x800B461C..0x800B4F88: GX vertex-array setup for one
// shape (fn_800B461C, 2412 bytes). Resolves the position/normal/texcoord
// addrs (from the +0x42C reference, or the override object passed in arg2),
// rebuilds the cached attribute-format word at mesh+0x34 when it is zero,
// pushes the format through the 8-slot cache at +0x52C (fn_800B44E0),
// optionally skins the vertices into the bounce buffer +0x470 when the
// *self vtable slot 0x340 reports a skinned shape, then GXSetArray()s
// attributes 9/10/11/13+ and records the enabled-attribute mask at +0x554.
// Reconstructed from the retail disassembly (m2c draft cleaned up; every
// call's arguments traced in the asm). The colour word at +0x43C is spread
// into four stack bytes exactly as retail stores them (low byte first).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;
typedef igF32 f32;

struct AttrData {
    void* pos;              // +0
    void* nrm;              // +4
    void* tex;              // +8
    u8 _0C[0x2C - 0xC];
    void* extra[1];         // +0x2C, word 11 (further entries follow)
};

struct MeshObj {
    void** vtable;          // +0
    s32 f04;                // +4
    AttrData* data;         // +8
    u32 count;              // +0xC
    s32 f10;                // +0x10
    MeshObj* mesh14;        // +0x14 (read on the override object)
    u8 _18[0x20 - 0x18];
    void* weights;          // +0x20
    void* indices;          // +0x24
    u8 _28[0x34 - 0x28];
    u32 cacheFlags;         // +0x34
};

struct Self {
    void** vtable;          // +0
    u8 _04[0x50 - 4];
    void* mats;             // +0x50
    u8 _54[0x410 - 0x54];
    s32 f410;               // +0x410
    u8 _414[0x42C - 0x414];
    MeshObj* ref42C;        // +0x42C
    s32 f430;               // +0x430
    u8 _434[0x43C - 0x434];
    u32 colour43C;          // +0x43C
    s32 f440;               // +0x440
    u8 _444[0x448 - 0x444];
    s32 f448;               // +0x448
    u8 _44C;                // +0x44C
    u8 flag44D;             // +0x44D
    u8 _44E[0x460 - 0x44E];
    s32 f460;               // +0x460
    u8 _464[0x468 - 0x464];
    u32 capacity468;        // +0x468
    u8 flag46C;             // +0x46C
    u8 _46D[0x470 - 0x46D];
    void* slot470;          // +0x470
    u8 _474[0x4EC - 0x474];
    u8 flag4EC;             // +0x4EC
    u8 _4ED[0x4F4 - 0x4ED];
    s32 mode4F4;            // +0x4F4
    u8 _4F8[0x518 - 0x4F8];
    s32 f518;               // +0x518
    u8 _51C[0x528 - 0x51C];
    u32 f528;               // +0x528
    u32 slots[8];           // +0x52C
    u32 f54C;               // +0x54C
    u32 f550;               // +0x550
    u32 result554;          // +0x554
    u8 flag558;             // +0x558
    u8 _559[0x6AC - 0x559];
    s32 f6AC;               // +0x6AC
};

extern "C" {
extern u8 lbl_8023A29C;
void fn_800B4188(void*, s32, void*, void*, void*, s32, void*);
void fn_800B4284(void*, s32, void*, void*, s32, void*);
void fn_800B4368(void*, s32, void*, void*, void*, s32, void*);
void fn_800B43F4(void*, s32, void*, void*, void*, s32, void*);
void fn_800B44E0(void*, s32, u32);
s32 fn_800B90B4(void*, s32, u32, s32);
u32* fn_800B9204(void*);
void fn_8018DAE0(s32, s32);
void fn_8018DFA8(s32);
void fn_8018E7D8();
void fn_8019040C(s32, u32*);
void fn_80190500(s32, u32*);
void fn_80190638(s32, s32, s32, s32, s32, s32, s32);
void DCFlushRange(void*, u32);
void GXSetArray(s32, void*, s32);
}

// Mesh attribute-format flags word behind vtable slot 0x58 (retail loads
// word 0 of the returned pointer; callers keep a pointer to it).
static u32* meshFormatWord(MeshObj* mesh) {
    return ((u32* (*)(MeshObj*)) mesh->vtable[0x58 / 4])(mesh);
}

// Normal-stream address: zero when the override is in use or the stored
// pointer is null; otherwise slot 0x58 is called (which may refresh the
// stored pointer) and the field is reloaded. Retail tests bit 0x400000 of
// the returned format word in both arms and reloaded the same field, so
// only the call and the reload are observable.
static void* meshNormals(MeshObj* mesh) {
    void* nrm = mesh->data->nrm;
    if (nrm == 0)
        return 0;
    (void)(*meshFormatWord(mesh) & 0x400000);
    return mesh->data->nrm;
}

extern "C" void fn_800B461C(Self* self, MeshObj* overrideObj, f32* unusedPtr,
                            f32 unusedFloat) {
    u8 v340;
    u8 useOverride;
    void* pos;
    void* nrm;
    void* tex;
    MeshObj* mesh;
    u32 flags;
    u32 slot;
    s32 f448mode;
    s32 attrMode;
    s32 enabled;
    s32 mode30;
    u32 colour;
    u8 colourBytes[4];
    u32 colourWord;
    s32 colourMode;
    u32 extraCount;
    s32 i;

    (void)unusedPtr;
    (void)unusedFloat;

    self->f410 = 0;
    v340 = ((u8 (*)(Self*)) self->vtable[0x340 / 4])(self);
    useOverride = 0;
    if (overrideObj != 0 && overrideObj->f10 == 0)
        useOverride = 1;

    if (useOverride) {
        pos = 0;
    } else {
        pos = self->ref42C->data->pos;
    }
    if (useOverride) {
        nrm = 0;
    } else {
        nrm = meshNormals(self->ref42C);
    }
    if (useOverride) {
        tex = 0;
    } else {
        tex = self->ref42C->data->tex;
    }
    if (useOverride) {
        mesh = overrideObj->mesh14;
    } else {
        mesh = self->ref42C;
    }

    if (mesh->cacheFlags == 0) {
        u32 s = *meshFormatWord(mesh);
        mesh->cacheFlags = 1;
        if (s & 2) {
            if ((s & 0x400000) && (s & 0x800000))
                mesh->cacheFlags |= 0x80;
            mesh->cacheFlags |= 2;
        }
        if (s & 4)
            mesh->cacheFlags |= 4;
        mesh->cacheFlags |= (s >> 13) & 0x78;
        if ((s >> 20) & 3)
            mesh->cacheFlags |= 0x40;
    }

    if (self->flag558 != 0) {
        flags = (mesh->cacheFlags & ~0x3Au) | 9;
    } else {
        flags = mesh->cacheFlags;
    }

    if (self->flag44D != 0) {
        flags = mesh->cacheFlags;
        if (self->slots[self->f550] != flags) {
            fn_800B44E0(self, (s32) self->f550, flags);
            self->slots[self->f550] = flags;
        }
        slot = self->f550;
    } else if (self->f528 != flags || lbl_8023A29C != 0) {
        u32 idx = 0;
        while (idx < 8 && self->slots[idx] != flags)
            idx++;
        if (idx == 8 || lbl_8023A29C != 0) {
            u32 rr = self->f54C;
            self->f54C = (rr + 1) & 7;
            fn_800B44E0(self, (s32) rr, flags);
            self->slots[rr] = flags;
            slot = rr;
        } else {
            slot = idx;
        }
    } else {
        slot = self->f550;
    }
    self->f528 = flags;
    self->f550 = slot;

    f448mode = 0;
    if (self->f448 != -1 && self->f6AC == 0)
        f448mode = 1;
    if (f448mode != 0 || useOverride != 0) {
        mode30 = 1;
    } else if (mesh->count >= 0xFFu) {
        mode30 = 3;
    } else {
        mode30 = 2;
    }
    fn_8018DFA8(mode30);

    enabled = 0;
    if (self->flag558 != 0) {
        fn_8018DAE0(9, 1);
        enabled = 1;
        if (flags & 0x40) {
            if (((*meshFormatWord(self->ref42C) >> 20) & 3) == 2) {
                enabled |= 0x40;
            } else {
                enabled |= 0x80;
            }
        }
    } else if (v340 != 0) {
        if (self->f430 != 0) {
            void* skinPos = self->ref42C->data->pos;
            void* skinNrm = meshNormals(self->ref42C);
            u32 isTriple = flags & 0x80;
            s32 elemSize = 1;
            s32 strideN;
            s32 maxSlots;
            u32* bufRet;
            void* out;
            void* nrmOut;

            strideN = (s32)((*meshFormatWord(mesh) >> 4) & 0xF);
            if (isTriple != 0) {
                elemSize = 4;
            } else if (flags & 2) {
                elemSize = 2;
            }
            if (self->f460 < 1 ||
                self->capacity468 < (u32)(elemSize * 12 * (s32) mesh->count)) {
                maxSlots = self->f460;
                if (maxSlots < 8)
                    maxSlots = 8;
                fn_800B90B4(self, maxSlots, mesh->count, elemSize);
            }
            bufRet = fn_800B9204(self);
            out = (void*) *bufRet;
            self->flag46C = 1;
            self->slot470 = (void*)(bufRet + 1);
            if (strideN == 1) {
                fn_800B4284(skinPos, (s32) mesh->count, self->mats,
                            mesh->indices, strideN, out);
            } else {
                fn_800B4188(skinPos, (s32) mesh->count, self->mats,
                            mesh->weights, mesh->indices, strideN, out);
            }
            fn_8018DAE0(9, mode30);
            GXSetArray(9, out, 12);
            enabled = 1;
            if (skinNrm == 0) {
                fn_8018DAE0(10, 0);
            } else {
                nrmOut = (char*) out + mesh->count * 12;
                if (isTriple != 0) {
                    fn_800B43F4(skinNrm, (s32) mesh->count, self->mats,
                                mesh->weights, mesh->indices, strideN, nrmOut);
                } else {
                    fn_800B4368(skinNrm, (s32) mesh->count, self->mats,
                                mesh->weights, mesh->indices, strideN, nrmOut);
                }
                if (isTriple != 0) {
                    fn_8018DAE0(0x19, mode30);
                    GXSetArray(10, nrmOut, 36);
                    enabled |= 0x100;
                } else {
                    fn_8018DAE0(10, mode30);
                    GXSetArray(10, nrmOut, 12);
                    enabled |= 2;
                }
            }
            DCFlushRange(out, (u32)(elemSize * 12 * (s32) mesh->count));
            fn_8018E7D8();
        } else {
            fn_8018DAE0(9, 1);
            enabled = 0x10;
            if (nrm == 0) {
                fn_8018DAE0(10, 0);
            } else if (flags & 0x80) {
                fn_8018DAE0(0x19, 1);
                enabled |= 0x200;
            } else {
                fn_8018DAE0(10, 1);
                enabled |= 0x20;
            }
        }
    } else {
        fn_8018DAE0(9, mode30);
        if (useOverride == 0)
            GXSetArray(9, pos, 12);
        enabled = 1;
        if ((mesh->cacheFlags & 2) == 0) {
            fn_8018DAE0(10, 0);
        } else if (flags & 0x80) {
            fn_8018DAE0(0x19, mode30);
            if (useOverride == 0)
                GXSetArray(10, nrm, 36);
            enabled |= 0x100;
        } else {
            fn_8018DAE0(10, mode30);
            if (useOverride == 0)
                GXSetArray(10, nrm, 12);
            enabled |= 2;
        }
    }

    if ((mesh->cacheFlags & 4) == 0) {
        fn_8018DAE0(11, 0);
        colour = self->colour43C;
        colourBytes[0] = (u8) colour;
        colourBytes[1] = (u8)(colour >> 8);
        colourBytes[2] = (u8)(colour >> 16);
        colourBytes[3] = (u8)(colour >> 24);
        {
            union {
                u8 bytes[4];
                u32 word;
            } colourCopy;
            colourCopy.bytes[0] = colourBytes[0];
            colourCopy.bytes[1] = colourBytes[1];
            colourCopy.bytes[2] = colourBytes[2];
            colourCopy.bytes[3] = colourBytes[3];
            colourWord = colourCopy.word;
        }
        if (self->flag4EC != 0) {
            colourMode = self->mode4F4;
            if (colourMode == 1 || colourMode == 5) {
                fn_8019040C(0, &colourWord);
                fn_80190638(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            } else if (colourMode == 2 || colourMode == 3) {
                fn_80190500(0, &colourWord);
                fn_80190638(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            } else if (colourMode == 0 || colourMode == 4) {
                fn_80190638(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            }
        } else {
            fn_80190500(4, &colourWord);
            fn_80190500(5, &colourWord);
            fn_80190638(4, 0, 1, 0, 0, 0, 2);
            fn_80190638(5, 0, 1, 0, 0, 0, 2);
            self->f518 |= 0x100;
        }
    } else {
        fn_8018DAE0(11, mode30);
        if (useOverride == 0)
            GXSetArray(11, tex, 4);
        enabled |= 4;
    }

    if (self->flag558 != 0) {
        fn_8018DAE0(13, 1);
    } else {
        extraCount = (mesh->cacheFlags >> 3) & 7;
        if (extraCount == 0) {
            fn_8018DAE0(13, 0);
        } else {
            for (i = 0; (u32) i < extraCount; i++) {
                s32 attr = i + 13;
                fn_8018DAE0(attr, mode30);
                if (useOverride == 0) {
                    void* extra = ((void**) self->ref42C->data)[i + 11];
                    GXSetArray(attr, extra, 8);
                }
            }
            enabled |= 8;
            if (extraCount != 1)
                enabled |= 0x40000000;
        }
    }

    self->result554 = (u32) enabled;
}
