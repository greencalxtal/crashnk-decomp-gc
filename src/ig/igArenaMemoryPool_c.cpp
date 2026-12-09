// Engine unit .text 0x800199AC..0x80019E8C: igArenaMemoryPool accessors and
// the allocation wrappers around vtable +0x160 (the allocator core). Retail
// names are unknown for all of them: they are vtable slots and keep their fn_
// symbols.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"
#include "string.h"

// vtable +0x80
extern "C" igResult fn_800199AC(igArenaMemoryPool* self) {
    return lbl_802339DC;
}

// vtable +0x84
extern "C" igU64 fn_800199BC(igArenaMemoryPool* self) {
    return self->_08->_808;
}

// vtable +0x98: set the 64-bit limit, refused when above the pool size
extern "C" igResult fn_800199CC(igArenaMemoryPool* self, igU64 value) {
    igU64 limit = self->_50;
    if (limit == 0 || !(limit < value)) {
        self->_48 = value;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

// vtable +0x9C
extern "C" igU64 fn_80019A24(igArenaMemoryPool* self) {
    return self->_48;
}

// vtable +0xF4
extern "C" igResult fn_80019A34(igArenaMemoryPool* self, igU32 value) {
    self->_58 = value;
    self->_74 = 0;
    if (self->vf_078())
        self->vf_0E4(self->vf_0B4(0x2000));
    return lbl_802339D8;
}

// vtable +0xF8
extern "C" igU32 fn_80019ACC(igArenaMemoryPool* self) {
    return self->_58;
}

// vtable +0x88
extern "C" igResult fn_80019AD4(igArenaMemoryPool* self, igU16 value) {
    self->_5C = value;
    return lbl_802339D8;
}

// vtable +0x8C
extern "C" igU16 fn_80019AE8(igArenaMemoryPool* self) {
    return self->_5C;
}

// vtable +0x90
extern "C" igResult fn_80019AF0(igArenaMemoryPool* self, igS32 value) {
    self->_38 = value;
    return lbl_802339D8;
}

// vtable +0x94
extern "C" igS32 fn_80019B04(igArenaMemoryPool* self) {
    return self->_38;
}

// vtable +0xA0
extern "C" igU64 fn_80019B0C(igArenaMemoryPool* self) {
    return self->_48 - self->_28;
}

// vtable +0xA4
extern "C" igU64 fn_80019B28(igArenaMemoryPool* self) {
    return self->_20;
}

// vtable +0xA8
extern "C" igU64 fn_80019B38(igArenaMemoryPool* self) {
    return self->_28;
}

// vtable +0xFC
extern "C" igU64 fn_80019B48(igArenaMemoryPool* self) {
    return self->_78;
}

// vtable +0x100
extern "C" igU64 fn_80019B58(igArenaMemoryPool* self) {
    return self->_80;
}

extern "C" igS32 fn_80019B68(igArenaMemoryPool* self) {
    return self->_08->_7EC / 2;
}

extern "C" igU32 fn_80019B7C(igArenaMemoryPool* self) {
    return self->_08->_7F0;
}

// vtable +0x104
extern "C" igU64 fn_80019B88(igArenaMemoryPool* self) {
    return self->_30;
}

// vtable +0xAC
extern "C" igU64 fn_80019B98(igArenaMemoryPool* self) {
    return self->_48 - self->_28;
}

// vtable +0xB0
extern "C" void* fn_80019BB4(igArenaMemoryPool* self) {
    return self->vf_0B4(self->_38);
}

extern "C" void fn_80019BE4(igArenaMemoryPool* self) {
    if (self->_10)
        self->_10->vf_078(1);
}

extern "C" void fn_80019C24(igArenaMemoryPool* self) {
    if (self->_10)
        self->_10->vf_070();
}

extern "C" void* fn_80019C60(igArenaMemoryPool* self, void* value) {
    if (self->_10)
        self->_10->vf_070();
    return value;
}

// vtable +0xB4: allocate `size` bytes with the default alignment
extern "C" void* fn_80019CB0(igArenaMemoryPool* self, igU32 size) {
    return self->vf_160(0, size, self->_5C);
}

// vtable +0xB8: allocate with an explicit alignment
extern "C" void* fn_80019CE8(igArenaMemoryPool* self, igU32 size, igU32 align) {
    return self->vf_160(0, size, align);
}

// vtable +0xBC: allocate count * size zeroed bytes
extern "C" void* fn_80019D24(igArenaMemoryPool* self, igU32 count, igU32 size) {
    igU32 total = count * size;
    void* p = self->vf_160(0, total, self->_5C);
    if (p && total) {
        if (((self->_70 >> 1) & 1) || !(self->_70 & 4))
            memset(p, 0, total);
    }
    return p;
}

// vtable +0xC0: same with an explicit alignment
extern "C" void* fn_80019DAC(igArenaMemoryPool* self, igU32 count, igU32 size, igU32 align) {
    igU32 total = count * size;
    void* p = self->vf_160(0, total, align);
    if (p && total) {
        if (((self->_70 >> 1) & 1) || !(self->_70 & 4))
            memset(p, 0, total);
    }
    return p;
}

// vtable +0xC4: reallocate with the default alignment
extern "C" void* fn_80019E30(igArenaMemoryPool* self, void* ptr, igU32 size) {
    return self->vf_160(ptr, size, self->_5C);
}

// vtable +0xC8
extern "C" void* fn_80019E60(igArenaMemoryPool* self, void* ptr, igU32 size, igU32 align) {
    return self->vf_160(ptr, size, align);
}
