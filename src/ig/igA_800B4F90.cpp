// Engine unit .text 0x800B4F90..0x800B8BC0: the primitive renderer
// (fn_800B4F90, 15408 bytes). Called by the primitive dispatch in
// igA_800B3A7C with (self, vertex count, first vertex, GX primitive mode).
// Depending on the object state it either
//   - expands every vertex into a camera-facing quad ("sprite" path,
//     self+0x558 byte set), batching 32 centres at a time through a
//     matrix, or
//   - streams `count` vertices straight into the GX FIFO: indexed when
//     self+0x430 is present, sequential otherwise. The vertex format
//     word at self+0x554 selects position / normal (+tangent/bitangent
//     interleaved behind it) / colour / texcoord streams, a skinned
//     scratch position buffer (bit 0x10), bone-rotated normals
//     (bits 0x20 / 0x200, done with paired singles in retail), and a
//     fully generic bit-driven loop when bit 0x40000000 is set.
// When the real streams are not usable (self+0x448 == -1 or
// self+0x6AC != 0) each attribute group is replaced by a dummy write of
// the vertex index as u8 (index space < 255) or u16 -- the GX vertex
// format prepared by the caller expects exactly that many FIFO words.
// The retail code is paired-single for the bone rotations; this is the
// scalar equivalent with the same products and the same FIFO order.
// Reconstructed from the retail disassembly (m2c draft cleaned up);
// every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;
typedef igU16 u16;
typedef igU8 u8;

struct V3 {
    f32 x, y, z;
};

struct Attrs;
struct Ref;

struct MatList {
    u8 _00[8];
    s32 count;      // +8
    u8 _0C[4];
    f32* mats;      // +0x10, 16 floats per matrix
};

struct Ref {
    void** vtable;  // +0
    s32 f04;        // +4
    Attrs* attrs;   // +8
    s32 indexSpace; // +0xC: compared against 255 for the dummy width
    u8 _10[0x20 - 0x10];
    f32* weights;   // +0x20 (skin weights, stride floats per vertex)
    u8* boneIndices;// +0x24 (first bone index per vertex)
    u8 _28[0x34 - 0x28];
    u32 flags34;    // +0x34: texcoord count at bits 3..5
};

// Attribute stream pointers. Slot 0 position (vec3 array), 1 normal
// (vec3 array; tangent/bitangent are the next two vec3s of each record
// when present), 2 colour (u32 array), 11.. texcoord vec2 arrays,
// 15 sprite half-size array, 17/18 tangent/bitangent presence markers.
struct Attrs {
    void* f[19];
};

struct IdxObj {
    u8 _00[0xC];
    u16* indices;   // +0xC
};

struct Self {
    void** vtable;  // +0
    u8 _04[0x50 - 0x04];
    f32* mats;      // +0x50, 16 floats per bone matrix
    u8 _54[0x42C - 0x54];
    Ref* ref42C;    // +0x42C
    IdxObj* idx430; // +0x430
    u8 _434[0x448 - 0x434];
    s32 f448;       // +0x448
    u8 _44C[0x454 - 0x44C];
    MatList* list454; // +0x454
    u8 _458[0x550 - 0x458];
    s32 vtxFmt550;  // +0x550 (GX vertex format word for GXBegin)
    s32 format554;  // +0x554 vertex format bits (see header)
    u8 sprite558;   // +0x558
    u8 _559[3];
    f32 spriteHalf55C; // +0x55C
    f32* scratch560;   // +0x560 skinned position scratch (vec3 array)
    s32 scratchCap564; // +0x564 capacity in vertices
    u8 _568[0x6AC - 0x568];
    s32 f6AC;       // +0x6AC
};

extern "C" {
void GXBegin(s32 mode, s32 vtxFmt, s32 nverts); // GXBegin
void fn_80007024(void* dst, void* ctor, void* dtor, s32 elemSize, s32 count);
void fn_800A6E3C(void* dst, void* src);
void fn_800A8D9C(void* mat, void* in, void* out, s32 count);
void fn_800B4188(f32* pos, s32 count, f32* mats, f32* weights, u8* indices, s32 stride, f32* out);
void fn_800B4284(f32* pos, s32 count, f32* mats, u8* indices, s32 stride, f32* out);
void* fn_8005A8B4(void* self);
void fn_800B8BC0();
extern f32 lbl_8023A278[];
}

#pragma always_inline on

// FIFO writes (retail stores to the GX write FIFO at 0xCC008000).
static inline void fifoF32(f32 v) { *(volatile f32*)0xCC008000 = v; }
static inline void fifoU32(u32 v) { *(volatile u32*)0xCC008000 = v; }
// A model colour is four bytes R,G,B,A in memory; a little-endian host has to
// swap the loaded word so the FIFO gets them in that order.
#ifdef PORT
static inline void fifoColour(u32 v) { fifoU32(__builtin_bswap32(v)); }
#else
#define fifoColour fifoU32
#endif
static inline void fifoU8(u32 v) { *(volatile u8*)0xCC008000 = (u8)v; }
static inline void fifoU16(u32 v) { *(volatile u16*)0xCC008000 = (u16)v; }

static inline void emitVec3(const f32* v) {
    fifoF32(v[0]);
    fifoF32(v[1]);
    fifoF32(v[2]);
}

// One dummy attribute group: the vertex index as u8 or u16.
static inline void emitDummy(s32 value, s32 smallIndex) {
    if (smallIndex != 0)
        fifoU8((u32)value);
    else
        fifoU16((u32)value);
}

// Normal rotated by the first bone matrix (retail paired-single block):
// out = M[bone] * in, upper 3x3 only, bone = bones[slot * stride].
static inline void emitRotatedNormal(f32* mats, u8* bones, s32 stride, s32 slot, const f32* in) {
    const f32* m = mats + bones[slot * stride] * 16;
    fifoF32(m[0] * in[0] + m[4] * in[1] + m[8] * in[2]);
    fifoF32(m[1] * in[0] + m[5] * in[1] + m[9] * in[2]);
    fifoF32(m[2] * in[0] + m[6] * in[1] + m[10] * in[2]);
}

// Ref vtable slot 0x58 returns a pointer to a flags word.
static inline u32* refFlags(Ref* ref) {
    return (u32*)((u32* (*)(Ref*))ref->vtable[0x58 / 4])(ref);
}

// Self vtable slot 0x340. The retail call sites set only r3/r4; there is
// no third argument in the asm (r5 holds a stale register at the second
// call site), so both helpers take exactly the two traced arguments.
static inline s32 self340Int(Self* self, s32 arg) {
    return ((s32 (*)(Self*, s32))self->vtable[0x340 / 4])(self, arg);
}
static inline s32 self340Ptr(Self* self, f32* arg) {
    return ((s32 (*)(Self*, f32*))self->vtable[0x340 / 4])(self, arg);
}

// One sprite quad: a triangle strip of four corners around the centre,
// with (0,0) (0,1) (1,0) (1,1) texcoords and, for the colour formats, a
// dummy index-colour after each position.
static inline void emitSpriteQuad(Self* self, const V3* centre, f32 hx, f32 hy,
                                  s32 dummyColour, s32 smallIndex, s32 globalIndex) {
    f32 x = centre->x;
    f32 y = centre->y;
    f32 z = centre->z;
    GXBegin(0x98, self->vtxFmt550, 4);
    fifoF32(x - hx); fifoF32(y + hy); fifoF32(z);
    if (dummyColour != 0) emitDummy(globalIndex, smallIndex);
    fifoF32(0.0f); fifoF32(0.0f);
    fifoF32(x - hx); fifoF32(y - hy); fifoF32(z);
    if (dummyColour != 0) emitDummy(globalIndex, smallIndex);
    fifoF32(0.0f); fifoF32(1.0f);
    fifoF32(x + hx); fifoF32(y + hy); fifoF32(z);
    if (dummyColour != 0) emitDummy(globalIndex, smallIndex);
    fifoF32(1.0f); fifoF32(0.0f);
    fifoF32(x + hx); fifoF32(y - hy); fifoF32(z);
    if (dummyColour != 0) emitDummy(globalIndex, smallIndex);
    fifoF32(1.0f); fifoF32(1.0f);
}

extern "C" void fn_800B4F90(Self* self, s32 count, s32 start, s32 mode) {
    f32* posBase;
    f32* nrmBase;
    u32* colourBase;
    f32* tex0Base;
    f32* tanBase;
    f32* bitanBase;

    {
        Ref* ref = self->ref42C;
        posBase = ref->attrs->f[0] != 0 ? (f32*)ref->attrs->f[0] : (f32*)0;
    }
    {
        // Retail selects between two loads of the same +4 stream pointer
        // on this flag bit; both arms yield that pointer. The vcall is
        // still issued (stream selection may have side effects).
        Ref* ref = self->ref42C;
        if (ref->attrs->f[1] != 0) {
            u32* w = refFlags(ref);
            if ((*w & 0x400000U) != 0)
                nrmBase = (f32*)self->ref42C->attrs->f[1];
            else
                nrmBase = (f32*)self->ref42C->attrs->f[1];
        } else {
            nrmBase = (f32*)0;
        }
    }
    {
        Ref* ref = self->ref42C;
        colourBase = ref->attrs->f[2] != 0 ? (u32*)ref->attrs->f[2] : (u32*)0;
    }
    {
        Ref* ref = self->ref42C;
        tex0Base = ref->attrs->f[11] != 0 ? (f32*)ref->attrs->f[11] : (f32*)0;
    }
    {
        Ref* ref = self->ref42C;
        if (ref->attrs->f[17] != 0) {
            u32* w = refFlags(ref);
            if ((*w & 0x400000U) != 0)
                tanBase = (f32*)((char*)self->ref42C->attrs->f[1] + 0xC);
            else
                tanBase = (f32*)0;
        } else {
            tanBase = (f32*)0;
        }
    }
    {
        Ref* ref = self->ref42C;
        if (ref->attrs->f[18] != 0) {
            u32* w = refFlags(ref);
            if ((*w & 0x800000U) != 0)
                bitanBase = (f32*)((char*)self->ref42C->attrs->f[1] + 0x18);
            else
                bitanBase = (f32*)0;
        } else {
            bitanBase = (f32*)0;
        }
    }

    if (count == 0)
        return;

    s32 useReal = 0;
    if (self->f448 != -1 && self->f6AC == 0)
        useReal = 1;

    Ref* ref = self->ref42C;
    s32 smallIndex = (u32)ref->indexSpace < 255U ? 1 : 0;
    self340Int(self, ref->indexSpace);
    lbl_8023A278[2] += (f32)count;
    s32 flag340 = self340Ptr(self, lbl_8023A278);

    if (self->sprite558 != 0) {
        V3 buf[32];
        f32 mat[16];
        fn_80007024(buf, (void*)&fn_800B8BC0, (void*)0, 0xC, 0x20);
        MatList* list = self->list454;
        fn_800A6E3C(mat, list->mats + (list->count - 1) * 16);
        f32* centres = (f32*)self->ref42C->attrs->f[0];
        f32* sizes = (f32*)self->ref42C->attrs->f[15];
        s32 format = self->format554;
        s32 remaining = count;
        s32 first = start;
        while (remaining > 0) {
            s32 chunk = remaining > 0x20 ? 0x20 : remaining;
            fn_800A8D9C(mat, centres + first * 3, buf, chunk);
            for (s32 i = 0; i < chunk; i++) {
                s32 global = first + i;
                switch (format) {
                case 0x1:
                    emitSpriteQuad(self, &buf[i], self->spriteHalf55C, self->spriteHalf55C, 0, smallIndex, global);
                    break;
                case 0x5:
                    emitSpriteQuad(self, &buf[i], self->spriteHalf55C, self->spriteHalf55C, 1, smallIndex, global);
                    break;
                case 0x41:
                    emitSpriteQuad(self, &buf[i], sizes[global * 2], sizes[global * 2 + 1], 0, smallIndex, global);
                    break;
                case 0x81:
                    emitSpriteQuad(self, &buf[i], sizes[global], sizes[global], 0, smallIndex, global);
                    break;
                case 0x45:
                    emitSpriteQuad(self, &buf[i], sizes[global * 2], sizes[global * 2 + 1], 1, smallIndex, global);
                    break;
                case 0x85:
                    emitSpriteQuad(self, &buf[i], sizes[global], sizes[global], 1, smallIndex, global);
                    break;
                default:
                    break;
                }
            }
            remaining -= chunk;
            first += chunk;
        }
        return;
    }

    if (self->idx430 != (IdxObj*)0) {
        u16* indices = self->idx430->indices;
        u32 format = (u32)self->format554;
        s32 stride = 0;
        if ((u8)flag340 != 0) {
            u32* w = refFlags(self->ref42C);
            stride = (s32)((*w >> 4) & 0xF);
        }
        if (count >= 0xFFFF)
            count = 0xFFFE;
        GXBegin(mode, self->vtxFmt550, (u16)count);
        if ((format & 0x40000000U) != 0) {
            s32 texCount = (s32)((self->ref42C->flags34 >> 3) & 7);
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if ((format & 0x10U) != 0) {
                    emitVec3(self->scratch560 + (i - start) * 3);
                } else if (useReal != 0) {
                    emitVec3(posBase + idx * 3);
                } else {
                    emitDummy(idx, smallIndex);
                }
                if ((format & 0x102U) != 0) {
                    if (useReal != 0) {
                        emitVec3(nrmBase + idx * 3);
                        if ((format & 0x100U) != 0) {
                            emitVec3(tanBase + idx * 3);
                            emitVec3(bitanBase + idx * 3);
                        }
                    } else {
                        emitDummy(idx, smallIndex);
                    }
                } else if ((format & 0x20U) != 0) {
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + idx * 3);
                } else if ((format & 0x200U) != 0) {
                    for (s32 k = 0; k < 3; k++)
                        emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + (idx * 3 + k) * 3);
                }
                if ((format & 4U) != 0) {
                    if (useReal != 0)
                        fifoColour(colourBase[idx]);
                    else
                        emitDummy(idx, smallIndex);
                }
                for (s32 k = 0; k < texCount; k++) {
                    if (useReal != 0) {
                        const f32* tp = (const f32*)((char*)self->ref42C->attrs->f[11 + k] + idx * 8);
                        fifoF32(tp[0]);
                        fifoF32(tp[1]);
                    } else {
                        emitDummy(idx, smallIndex);
                    }
                }
            }
            return;
        }
        switch (format & 0xBFFFFFFFU) {
        case 0x1:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) emitVec3(posBase + idx * 3);
                else emitDummy(idx, smallIndex);
            }
            return;
        case 0x3:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) { emitVec3(posBase + idx * 3); emitVec3(nrmBase + idx * 3); }
                else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x101:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) { emitVec3(posBase + idx * 3); emitVec3(nrmBase + idx * 3); emitVec3(tanBase + idx * 3); emitVec3(bitanBase + idx * 3); }
                else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x5:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) { emitVec3(posBase + idx * 3); fifoColour(colourBase[idx]); }
                else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x105:
        case 0x7:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) {
                    emitVec3(posBase + idx * 3); emitVec3(nrmBase + idx * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + idx * 3); emitVec3(bitanBase + idx * 3); }
                    fifoColour(colourBase[idx]);
                } else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x9:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) { emitVec3(posBase + idx * 3); fifoF32(tex0Base[idx * 2]); fifoF32(tex0Base[idx * 2 + 1]); }
                else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x109:
        case 0xB:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) {
                    emitVec3(posBase + idx * 3); emitVec3(nrmBase + idx * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + idx * 3); emitVec3(bitanBase + idx * 3); }
                    fifoF32(tex0Base[idx * 2]); fifoF32(tex0Base[idx * 2 + 1]);
                } else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0xD:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) { emitVec3(posBase + idx * 3); fifoColour(colourBase[idx]); fifoF32(tex0Base[idx * 2]); fifoF32(tex0Base[idx * 2 + 1]); }
                else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x10D:
        case 0xF:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                if (useReal != 0) {
                    emitVec3(posBase + idx * 3); emitVec3(nrmBase + idx * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + idx * 3); emitVec3(bitanBase + idx * 3); }
                    fifoColour(colourBase[idx]);
                    fifoF32(tex0Base[idx * 2]); fifoF32(tex0Base[idx * 2 + 1]);
                } else { emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); emitDummy(idx, smallIndex); }
            }
            return;
        case 0x10:
            for (s32 i = start; i < start + count; i++)
                emitVec3(self->scratch560 + (i - start) * 3);
            return;
        case 0x210:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + (idx * 3 + k) * 3);
            }
            return;
        case 0x30:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + idx * 3);
            }
            return;
        case 0x14:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x34:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + idx * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x214:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + (idx * 3 + k) * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x18:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x38:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + idx * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x218:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + (idx * 3 + k) * 3);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x1C:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(idx, smallIndex);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x3C:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + idx * 3);
                emitDummy(idx, smallIndex);
                emitDummy(idx, smallIndex);
            }
            return;
        case 0x21C:
            for (s32 i = start; i < start + count; i++) {
                u16 idx = indices[i];
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, idx, nrmBase + (idx * 3 + k) * 3);
                emitDummy(idx, smallIndex);
                emitDummy(idx, smallIndex);
            }
            return;
        default:
            return;
        }
    }

    {
        u32 format = (u32)self->format554;
        if (count >= 0xFFFF)
            count = 0xFFFE;
        GXBegin(mode, self->vtxFmt550, (u16)count);
        s32 stride = 0;
        if ((u8)flag340 != 0) {
            u32* w = refFlags(self->ref42C);
            stride = (s32)((*w >> 4) & 0xF);
        }
        if ((format & 0x10U) != 0) {
            if (self->scratchCap564 < count) {
                self->scratchCap564 = count;
                void* ctx = fn_8005A8B4(self);
                self->scratch560 = (f32*)((void* (*)(void*, void*, s32))(*(void***)ctx)[0xC4 / 4])(ctx, self->scratch560, self->scratchCap564 * 0xC);
            }
            s32 off = start * stride;
            if (stride != 1) {
                fn_800B4188(posBase + start * 3, count, self->mats,
                            self->ref42C->weights + off,
                            self->ref42C->boneIndices + off, stride, self->scratch560);
            } else {
                fn_800B4284(posBase + start * 3, count, self->mats,
                            self->ref42C->boneIndices + off, stride, self->scratch560);
            }
        }
        if ((format & 0x40000000U) != 0) {
            s32 texCount = (s32)((self->ref42C->flags34 >> 3) & 7);
            for (s32 i = start; i < start + count; i++) {
                if ((format & 0x10U) != 0) {
                    emitVec3(self->scratch560 + (i - start) * 3);
                } else if (useReal != 0) {
                    emitVec3(posBase + i * 3);
                } else {
                    emitDummy(i, smallIndex);
                }
                if ((format & 0x102U) != 0) {
                    if (useReal != 0) {
                        emitVec3(nrmBase + i * 3);
                        if ((format & 0x100U) != 0) {
                            emitVec3(tanBase + i * 3);
                            emitVec3(bitanBase + i * 3);
                        }
                    } else {
                        emitDummy(i, smallIndex);
                    }
                } else if ((format & 0x20U) != 0) {
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + i * 3);
                } else if ((format & 0x200U) != 0) {
                    for (s32 k = 0; k < 3; k++)
                        emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + (i * 3 + k) * 3);
                }
                if ((format & 4U) != 0) {
                    if (useReal != 0)
                        fifoColour(colourBase[i]);
                    else
                        emitDummy(i, smallIndex);
                }
                for (s32 k = 0; k < texCount; k++) {
                    if (useReal != 0) {
                        const f32* tp = (const f32*)((char*)self->ref42C->attrs->f[11 + k] + i * 8);
                        fifoF32(tp[0]);
                        fifoF32(tp[1]);
                    } else {
                        emitDummy(i, smallIndex);
                    }
                }
            }
            return;
        }
        switch (format & 0xBFFFFFFFU) {
        case 0x1:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) emitVec3(posBase + i * 3);
                else emitDummy(i, smallIndex);
            }
            return;
        case 0x3:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) { emitVec3(posBase + i * 3); emitVec3(nrmBase + i * 3); }
                else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x101:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) { emitVec3(posBase + i * 3); emitVec3(nrmBase + i * 3); emitVec3(tanBase + i * 3); emitVec3(bitanBase + i * 3); }
                else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x5:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) { emitVec3(posBase + i * 3); fifoColour(colourBase[i]); }
                else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x105:
        case 0x7:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) {
                    emitVec3(posBase + i * 3); emitVec3(nrmBase + i * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + i * 3); emitVec3(bitanBase + i * 3); }
                    fifoColour(colourBase[i]);
                } else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x9:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) { emitVec3(posBase + i * 3); fifoF32(tex0Base[i * 2]); fifoF32(tex0Base[i * 2 + 1]); }
                else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x109:
        case 0xB:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) {
                    emitVec3(posBase + i * 3); emitVec3(nrmBase + i * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + i * 3); emitVec3(bitanBase + i * 3); }
                    fifoF32(tex0Base[i * 2]); fifoF32(tex0Base[i * 2 + 1]);
                } else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0xD:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) { emitVec3(posBase + i * 3); fifoColour(colourBase[i]); fifoF32(tex0Base[i * 2]); fifoF32(tex0Base[i * 2 + 1]); }
                else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x10D:
        case 0xF:
            for (s32 i = start; i < start + count; i++) {
                if (useReal != 0) {
                    emitVec3(posBase + i * 3); emitVec3(nrmBase + i * 3);
                    if ((format & 0x100U) != 0) { emitVec3(tanBase + i * 3); emitVec3(bitanBase + i * 3); }
                    fifoColour(colourBase[i]);
                    fifoF32(tex0Base[i * 2]); fifoF32(tex0Base[i * 2 + 1]);
                } else { emitDummy(i, smallIndex); emitDummy(i, smallIndex); emitDummy(i, smallIndex); emitDummy(i, smallIndex); }
            }
            return;
        case 0x10:
            for (s32 i = start; i < start + count; i++)
                emitVec3(self->scratch560 + (i - start) * 3);
            return;
        case 0x210:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + (i * 3 + k) * 3);
            }
            return;
        case 0x30:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + i * 3);
            }
            return;
        case 0x14:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x34:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + i * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x214:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + (i * 3 + k) * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x18:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x38:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + i * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x218:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + (i * 3 + k) * 3);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x1C:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitDummy(i, smallIndex);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x3C:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + i * 3);
                emitDummy(i, smallIndex);
                emitDummy(i, smallIndex);
            }
            return;
        case 0x21C:
            for (s32 i = start; i < start + count; i++) {
                emitVec3(self->scratch560 + (i - start) * 3);
                for (s32 k = 0; k < 3; k++)
                    emitRotatedNormal(self->mats, self->ref42C->boneIndices, stride, i, nrmBase + (i * 3 + k) * 3);
                emitDummy(i, smallIndex);
                emitDummy(i, smallIndex);
            }
            return;
        default:
            return;
        }
    }
}
