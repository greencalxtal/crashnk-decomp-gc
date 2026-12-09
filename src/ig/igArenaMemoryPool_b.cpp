// Engine unit .text 0x800194D0..0x80019768: small igArenaMemoryPool methods
// (reset, set size limits, accessors). Retail names are unknown for all of
// them: they are vtable slots and keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"
#include "string.h"

extern "C" void fn_80016ED4(igArenaMemoryPool* pool, int arg);
extern "C" void fn_80014514(igArenaMemoryPool* pool, int arg);

#pragma dont_inline on
extern "C" void fn_800194D0(igArenaMemoryPool* self, int arg) {
    fn_80016ED4(self, arg);
    fn_80014514(self, arg);
}
#pragma dont_inline reset

// vtable +0x6C
extern "C" void fn_80019514(igArenaMemoryPool* self) {
    self->_20 = 0;
    self->_28 = 0;
    self->_78 = 0;
    self->_80 = 0;
    self->_3C = 0;
    self->_40 = 0;
    self->_88 = 0;
    self->_0C = 1;
    self->_74 = 0;
    if (self->_70 & 8)
        self->vf_07C(1);
    if (self->_58) {
        self->vf_0E4(self->vf_0B4(0x2000));
    }
}

// vtable +0x70: forget every allocation
extern "C" void fn_800195DC(igArenaMemoryPool* self) {
    if (self->_50 != 0) {
        self->_20 = 0;
        self->_28 = 0;
        self->_78 = 0;
        self->_80 = 0;
        self->_30 = 0;
        self->_3C = 0;
        self->_40 = 0;
        self->_88 = 0;
        if (self->_08)
            memset(self->_08, 0, sizeof(igArenaState));
    } else {
        fn_800194D0(self, 0);
    }
}

// vtable +0x74
extern "C" void fn_8001966C(igArenaMemoryPool* self) {
    self->_0C = 0;
    self->vf_070();
}

// vtable +0x78
extern "C" igU8 fn_800196A0(igArenaMemoryPool* self) {
    return self->_0C;
}

// vtable +0x5C
extern "C" igS32 fn_800196A8(igArenaMemoryPool* self) {
    return self->_14;
}

// vtable +0x54
extern "C" igResult fn_800196B0(igArenaMemoryPool* self, igS32 a, igU64 limit, igU8 c) {
    if (self->_0C == 0) {
        self->_14 = a;
        self->_08->_7F4 = a;
        igU64 size = limit & ~(igU64)3;
        self->_50 = size;
        self->_18 = c;
        self->_08->_7FC = (igU32)size;
        self->_08->_800 = (igU32)size;
        self->_08->_808 = (igU32)size;
        self->_20 = 0;
        self->_28 = 0;
        self->_78 = 0;
        self->_80 = 0;
        self->_30 = 0;
        self->_3C = 0;
        self->_40 = 0;
        self->_88 = 0;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

// vtable +0x58
extern "C" igU8 fn_80019758(igArenaMemoryPool* self) {
    return self->_18;
}

// vtable +0x68
extern "C" igU8 fn_80019760(igArenaMemoryPool* self) {
    return 0;
}
