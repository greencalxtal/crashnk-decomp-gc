// Engine unit .text 0x800E99E0..0x800EA480: attribute accessors of one
// geometry/vertex-stream object (24 functions).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Object layout (reconstructed from the disassembly):
//   +0x00 vtable, +0x08 data block, +0x0C element count,
//   +0x10/+0x14 base and stride of the copy source used by fn_800EA430,
//   +0x18 owner object (its vtable +0xC4 allocates the stream buffer),
//   +0x1C layout flags (bit 8/9 = the two interleaved variants),
//   +0x20/+0x24 matrix bases, +0x30 dirty flag (written by every setter and
//   flushed by fn_800EA2E4).
// Data block: +0x00 positions (12 B), +0x04 stream (12 or 36 B entries),
//   +0x08 4-byte handles, +0x2C pointer table (texcoords at [11+set],
//   matrix rows at [4]).
// The meta object returned by vtable +0x58 describes which sub-arrays exist
// (its +0x00 flag word is tested with the same bit layout as the +0x1C one).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU32 u32;
typedef igS32 s32;
typedef igF32 f32;

struct Vec2 {
    f32 x, y;
};

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

// Layout description returned by the virtual getter at vtable +0x58.
struct Layout {
    u32 flags;  // +0x00
};

struct Owner;

struct Data {
    Vec3* pos;      // +0x00
    u8* stream;     // +0x04
    u32* ptrs;      // +0x08
    u8 _0C[0x20];
    void** ptrTab;  // +0x2C
    u8 _30[0x0C];
    void* f3C;      // +0x3C
};

struct Self {
    void** vt;       // +0x00
    u32 f04;         // +0x04
    Data* data;      // +0x08
    u32 count;       // +0x0C
    u32 f10;         // +0x10
    u32 f14;         // +0x14
    Owner* owner;    // +0x18
    u32 flags;       // +0x1C
    u32 f20;         // +0x20
    u32 f24;         // +0x24
    u32 f28;         // +0x28
    u32 f2c;         // +0x2C
    s32 dirty;       // +0x30
};

struct Owner {
    void** vt;  // +0x00
};

// Descriptor filled by fn_800E9F98: the attribute selector/type/index come in,
// the address and element size go out.
struct Attr {
    u32 f00;    // +0x00 selector
    u32 type;   // +0x04
    u32 index;  // +0x08
    u32 f0C;    // +0x0C
    u32 ptr;    // +0x10
    u32 size;   // +0x14
    u32 f18;    // +0x18
};

// The colour array holds R,G,B,A bytes in memory (as loaded and as sent to the
// FIFO); the packers work on 0xRRGGBBAA values, so a little-endian host swaps.
#ifdef PORT
#define COLOUR_BE(v) __builtin_bswap32(v)
#else
#define COLOUR_BE(v) (v)
#endif

extern "C" {
extern u32 fn_800AF294(u8* b, u32 mode);
extern void fn_800AF394(u8* b, u32 mode, u32 v);
extern s32 fn_800AE070(Vec4* v, u32 format);
extern void fn_800AE3C0(Vec4* v, u32 format, u32 packed);
extern Data* fn_8005A6D8(Self* self, s32 a, s32 b);
extern void* fn_800D8D14(Self* self);
extern void DCStoreRangeNoSync(void* addr, u32 len);
extern void PPCSync();
extern void GXInvalidateVtxCache();
}

// 0x800E99E0: stream setup. Returns 0 when already set up, else the address
// of the stream area (+0x4C of the render object, advanced by the stream size
// and stepped back for the second interleaved variant).
extern "C" u32 fn_800E99E0(Self* self, u32* desc, u32 count, u32 size) {
    if (self->count != 0)
        return 0;
    self->count = count;
    self->flags = *desc;
    self->f10 = 0;
    self->f14 = size;
    self->dirty = 1;
    if (((self->flags >> 20) & 3) != 0)
        self->flags |= 2;
    self->data = fn_8005A6D8(self, 19, 4);
    u32 ptr = (u32)fn_800D8D14(self) + 0x4C;
    if ((*desc & 0x00400000) || (*desc & 0x00800000)) {
        Owner* owner = self->owner;
        u32 n = self->count * 36;
        void* buf = ((void* (*)(Owner*, u8*, u32))owner->vt[0xC4 / 4])(owner, self->data->stream, n);
        ptr += n;
        self->data->stream = (u8*)buf;
        if (*desc & 2)
            ptr -= self->count * 12;
        ((void (*)(Self*))self->vt[0xE8 / 4])(self);
    }
    return ptr;
}

// 0x800E9AF4: set position i.
extern "C" void fn_800E9AF4(Self* self, s32 index, const Vec3* v) {
    self->dirty = 1;
    Vec3* p = &self->data->pos[index];
    p->x = v->x;
    p->y = v->y;
    p->z = v->z;
}

// 0x800E9B28: get position i.
extern "C" void fn_800E9B28(Self* self, s32 index, Vec3* out) {
    Vec3* p = &self->data->pos[index];
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

// 0x800E9B54: position i address.
extern "C" Vec3* fn_800E9B54(Self* self, s32 index) {
    return &self->data->pos[index];
}

// 0x800E9B68: set normal i (36 B interleaved or 12 B stream entry).
extern "C" void fn_800E9B68(Self* self, s32 index, const Vec3* v) {
    self->dirty = 1;
    if (self->flags & 0x00400000) {
        Vec3* p = (Vec3*)(self->data->stream + index * 36);
        p->x = v->x;
        p->y = v->y;
        p->z = v->z;
    } else {
        Vec3* p = (Vec3*)(self->data->stream + index * 12);
        p->x = v->x;
        p->y = v->y;
        p->z = v->z;
    }
}

// 0x800E9BD4: get normal i.
extern "C" void fn_800E9BD4(Self* self, s32 index, Vec3* out) {
    if (self->flags & 0x00400000) {
        Vec3* p = (Vec3*)(self->data->stream + index * 36);
        out->x = p->x;
        out->y = p->y;
        out->z = p->z;
    } else {
        Vec3* p = (Vec3*)(self->data->stream + index * 12);
        out->x = p->x;
        out->y = p->y;
        out->z = p->z;
    }
}

// 0x800E9C38: normal i address.
extern "C" Vec3* fn_800E9C38(Self* self, s32 index) {
    if (self->flags & 0x00400000)
        return (Vec3*)(self->data->stream + index * 36);
    return (Vec3*)(self->data->stream + index * 12);
}

// 0x800E9C6C: set the second interleaved component of vertex i.
extern "C" void fn_800E9C6C(Self* self, s32 index, const Vec3* v) {
    self->dirty = 1;
    if (!(self->flags & 0x00400000))
        return;
    Vec3* p = (Vec3*)(self->data->stream + (index * 3 + 1) * 12);
    p->x = v->x;
    p->y = v->y;
    p->z = v->z;
}

// 0x800E9CB4: get the second interleaved component of vertex i.
extern "C" void fn_800E9CB4(Self* self, s32 index, Vec3* out) {
    if (!(self->flags & 0x00400000))
        return;
    Vec3* p = (Vec3*)(self->data->stream + (index * 3 + 1) * 12);
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

// 0x800E9CF4: second interleaved component address (0 when absent).
extern "C" Vec3* fn_800E9CF4(Self* self, s32 index) {
    if (self->flags & 0x00400000)
        return (Vec3*)(self->data->stream + (index * 3 + 1) * 12);
    return 0;
}

// 0x800E9D24: set the third interleaved component of vertex i.
extern "C" void fn_800E9D24(Self* self, s32 index, const Vec3* v) {
    self->dirty = 1;
    if (!(self->flags & 0x00800000))
        return;
    Vec3* p = (Vec3*)(self->data->stream + (index * 3 + 2) * 12);
    p->x = v->x;
    p->y = v->y;
    p->z = v->z;
}

// 0x800E9D6C: get the third interleaved component of vertex i.
extern "C" void fn_800E9D6C(Self* self, s32 index, Vec3* out) {
    if (!(self->flags & 0x00800000))
        return;
    Vec3* p = (Vec3*)(self->data->stream + (index * 3 + 2) * 12);
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

// 0x800E9DAC: third interleaved component address (0 when absent).
extern "C" Vec3* fn_800E9DAC(Self* self, s32 index) {
    if (self->flags & 0x00800000)
        return (Vec3*)(self->data->stream + (index * 3 + 2) * 12);
    return 0;
}

// 0x800E9DDC: store a packed colour for handle i.
extern "C" void fn_800E9DDC(Self* self, s32 index, u32 color) {
    self->dirty = 1;
    u8 b[4];
    b[0] = color;
    b[1] = color >> 8;
    b[2] = color >> 16;
    b[3] = color >> 24;
    Data* data = self->data;
    data->ptrs[index] = COLOUR_BE(fn_800AF294(b, 0));
}

// 0x800E9E4C: pack and store a colour vector for handle i.
extern "C" void fn_800E9E4C(Self* self, s32 index, Vec4* v) {
    self->dirty = 1;
    Data* data = self->data;
    data->ptrs[index] = COLOUR_BE(fn_800AE070(v, 0));
}

// 0x800E9EA0: read handle i as a colour and re-pack it.
extern "C" u32 fn_800E9EA0(Self* self, s32 index) {
    u8 b[4];
    u32 v = COLOUR_BE(self->data->ptrs[index]);
    fn_800AF394(b, 0, v);
    return fn_800AF294(b, 1);
}

// 0x800E9EE4: unpack handle i into a colour vector.
extern "C" void fn_800E9EE4(Self* self, s32 index, Vec4* v) {
    fn_800AE3C0(v, 0, COLOUR_BE(self->data->ptrs[index]));
}

// 0x800E9F1C: set texcoord [index] of set.
extern "C" void fn_800E9F1C(Self* self, s32 set, s32 index, const Vec2* v) {
    self->dirty = 1;
    Vec2* p = (Vec2*)((u8*)*(void**)((u32)self->data + (set + 11) * 4) + index * 8);
    p->x = v->x;
    p->y = v->y;
}

// 0x800E9F50: get texcoord [index] of set.
extern "C" void fn_800E9F50(Self* self, s32 set, s32 index, Vec2* out) {
    Vec2* p = (Vec2*)((u8*)*(void**)((u32)self->data + (set + 11) * 4) + index * 8);
    out->x = p->x;
    out->y = p->y;
}

// 0x800E9F7C: texcoord [index] of set address.
extern "C" Vec2* fn_800E9F7C(Self* self, s32 set, s32 index) {
    return (Vec2*)((u8*)*(void**)((u32)self->data + (set + 11) * 4) + index * 8);
}

// 0x800E9F98: fill an attribute descriptor (type switch). Each case sets the
// source address and element size; type 1 is the interleaved normal, types 7
// and 8 the second and third components, types 4 and 5 the matrix rows.
extern "C" void fn_800E9F98(Self* self, Attr* desc) {
    if (desc->f0C == 0)
        desc->f0C = self->count - desc->index;
    u32 sel = desc->f00;
    u32 index = desc->index;
    switch (desc->type) {
    case 0:
        desc->ptr = (u32)&self->data->pos[index];
        desc->size = 12;
        break;
    case 1:
        if (self->flags & 0x00400000) {
            Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
            u32 p;
            if (meta->flags & 0x00400000)
                p = (u32)self->data->stream + index * 36;
            else
                p = (u32)self->data->stream + index * 12;
            desc->ptr = p;
            desc->size = 36;
        } else {
            Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
            u32 p;
            if (meta->flags & 0x00400000)
                p = (u32)self->data->stream + index * 36;
            else
                p = (u32)self->data->stream + index * 12;
            desc->ptr = p;
            desc->size = 12;
        }
        break;
    case 2:
        desc->ptr = (u32)&self->data->ptrs[index];
        desc->size = 4;
        break;
    case 3:
        desc->ptr = (u32)((void**)self->data)[sel + 11] + index * 8;
        desc->size = 8;
        break;
    case 4: {
        Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
        u32 n = (meta->flags >> 4) & 0xF;
        desc->ptr = self->f20 + (sel + index * n) * 4;
        desc->size = n * 4;
        break;
    }
    case 5: {
        Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
        u32 n = (meta->flags >> 8) & 0xF;
        desc->ptr = self->f24 + sel + index * n;
        desc->size = n;
        break;
    }
    case 6: {
        Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
        u32 p;
        if (meta->flags & 0x00400000)
            p = (u32)self->data->stream + index * 36;
        else
            p = (u32)self->data->stream + index * 12;
        desc->ptr = p;
        desc->size = 12;
        break;
    }
    case 7:
        if (self->flags & 0x00400000) {
            Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
            u32 p;
            if (meta->flags & 0x00400000)
                p = (u32)self->data->stream + (index * 3 + 1) * 12;
            else
                p = 0;
            desc->ptr = p;
            desc->size = 36;
        } else {
            desc->ptr = 0;
            desc->size = 0;
        }
        break;
    case 8:
        if (self->flags & 0x00800000) {
            Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
            u32 p;
            if (meta->flags & 0x00800000)
                p = (u32)self->data->stream + (index * 3 + 2) * 12;
            else
                p = 0;
            desc->ptr = p;
            desc->size = 36;
        } else {
            desc->ptr = 0;
            desc->size = 0;
        }
        break;
    }
    desc->f18 = 0;
}

// 0x800EA2D8: mark dirty.
extern "C" void fn_800EA2D8(Self* self) {
    self->dirty = 1;
}

// 0x800EA2E4: write back the dirty ranges of every populated sub-array.
extern "C" void fn_800EA2E4(Self* self) {
    if (self->dirty == 0)
        return;
    Layout* meta = ((Layout* (*)(Self*))self->vt[0x58 / 4])(self);
    u32 flags = meta->flags;
    if (flags & 1)
        DCStoreRangeNoSync(self->data->pos, self->count * 12);
    if (flags & 2) {
        u32 n = self->count;
        if (flags & 0x00400000)
            n *= 3;
        DCStoreRangeNoSync(self->data->stream, n * 12);
    }
    if (flags & 4)
        DCStoreRangeNoSync(self->data->ptrs, self->count * 4);
    u32 n4 = (flags >> 4) & 0xF;
    if (n4 != 0)
        DCStoreRangeNoSync((void*)self->f20, n4 * (self->count * 4));
    u32 n8 = (flags >> 8) & 0xF;
    if (n8 != 0)
        DCStoreRangeNoSync((void*)self->f24, self->count * n8);
    s32 n16 = (flags >> 16) & 0xF;
    if (n16 != 0) {
        s32 len = self->count * 8;
        for (s32 i = 0; i < n16; i++)
            DCStoreRangeNoSync(*(void**)((u32)self->data + (i + 11) * 4), len);
    }
    u32 n20 = (flags >> 20) & 3;
    if (n20 != 0)
        DCStoreRangeNoSync(self->data->f3C, self->count * 4);
    PPCSync();
    GXInvalidateVtxCache();
    self->dirty = 0;
}

// 0x800EA430: copy count vertices from the +0x10 source (stride +0x14).
extern "C" void fn_800EA430(Self* self, Vec3* out) {
    for (u32 i = 0; i < self->count; i++) {
        Vec3* s = (Vec3*)((u8*)self->f10 + i * self->f14);
        f32 x = s->x, y = s->y, z = s->z;
        out[i].x = x;
        out[i].y = y;
        out[i].z = z;
    }
}
