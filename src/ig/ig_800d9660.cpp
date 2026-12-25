// ig unit .text 0x800D9660-0x800D999C: the two optional vec3 channels of a
// vertex data block (+0x8 of the object; arrays at block +0x44 and +0x48,
// enabled by bits 0x400000 / 0x800000 of the flags word) and the block
// allocations of the optional channels.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

struct Vec3 {
    igF32 x, y, z;
};

struct Block {
    igU8 _00[0x3C];
    void* _3C;
    void* _40;
    Vec3* _44;
    Vec3* _48;
};

struct VertexData {
    igU8 _00[8];
    Block* block;   // 0x08
    igU32 count;    // 0x0C
    igU8 _10[8];
    void* pool;     // 0x18
    igU32 flags;    // 0x1C
};

typedef igU32* (*FlagsFn)(void*);
typedef void* (*AllocFn)(void*, igU32);

extern "C" void fn_8004B2E0(void* p);

extern "C" void fn_800D9660(VertexData* self, igS32 i, const Vec3* in) {
    if (self->flags & 0x400000) {
        Vec3* v = &self->block->_44[i];
        igF32 x = in->x;
        igF32 y = in->y;
        igF32 z = in->z;
        v->x = x;
        v->y = y;
        v->z = z;
    }
}

extern "C" void fn_800D9698(VertexData* self, igS32 i, Vec3* out) {
    if (self->flags & 0x400000) {
        Vec3* v = &self->block->_44[i];
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
    }
}

extern "C" Vec3* fn_800D96D0(VertexData* self, igS32 i) {
    if (self->flags & 0x400000)
        return &self->block->_44[i];
    return 0;
}

extern "C" void fn_800D96F8(VertexData* self, igS32 i, const Vec3* in) {
    if (self->flags & 0x800000) {
        Vec3* v = &self->block->_48[i];
        igF32 x = in->x;
        igF32 y = in->y;
        igF32 z = in->z;
        v->x = x;
        v->y = y;
        v->z = z;
    }
}

extern "C" void fn_800D9730(VertexData* self, igS32 i, Vec3* out) {
    if (self->flags & 0x800000) {
        Vec3* v = &self->block->_48[i];
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
    }
}

extern "C" Vec3* fn_800D9768(VertexData* self, igS32 i) {
    if (self->flags & 0x800000)
        return &self->block->_48[i];
    return 0;
}

extern "C" void fn_800D9790(VertexData* self) {
    if (self->block->_40) {
        fn_8004B2E0(self->block->_40);
        self->block->_40 = 0;
    }
    if (self->block->_3C) {
        fn_8004B2E0(self->block->_3C);
        self->block->_3C = 0;
    }
}

extern "C" igU32 fn_800D97F8(VertexData* self) {
    igU32* flags = VFN(self, 0x58, FlagsFn)(self);
    igU32 size = 0;
    igU32 type = (*flags >> 20) & 3;
    if (type != 0) {
        size = self->count * ((igU8)type << 2);
        Block* block = self->block;
        block->_3C = VFN(self->pool, 0xB4, AllocFn)(self->pool, size);
    }
    self->block->_40 = 0;
    return size;
}

extern "C" void fn_800D9884(VertexData* self) {
    if (self->block->_44) {
        fn_8004B2E0(self->block->_44);
        self->block->_44 = 0;
    }
    if (self->block->_48) {
        fn_8004B2E0(self->block->_48);
        self->block->_48 = 0;
    }
}

extern "C" igU32 fn_800D98EC(VertexData* self) {
    igU32 flags = *VFN(self, 0x58, FlagsFn)(self);
    igU32 total = 0;
    if (flags & 0x400000) {
        total = self->count * 12;
        Block* block = self->block;
        block->_44 = (Vec3*)VFN(self->pool, 0xB4, AllocFn)(self->pool, total);
    }
    if (flags & 0x800000) {
        igU32 size = self->count * 12;
        Block* block = self->block;
        block->_48 = (Vec3*)VFN(self->pool, 0xB4, AllocFn)(self->pool, size);
        total += size;
    }
    return total;
}
