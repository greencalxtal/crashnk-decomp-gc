// ig unit .text 0x80103D30-0x80104058: constructor probe, destructor and
// constructor of the graph compile traversal (vtable lbl_80216B18).
#include "ig/ig_compile_graph.h"

extern "C" {
extern char lbl_8021DCA8[];
extern char lbl_80216578[];
extern char lbl_80216B18[];
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void* fn_80100A9C(void* self, igS32 flag);
void fn_800A66FC(void* matrix);
void* fn_80103D94(void* self, igS32 flags);
void* fn_80103F48(void* self);
}

typedef igRef<igObject> Ref;

/* The reference members the destructor releases. */
struct Refs {
    void* vt;
    igU8 _04[0x1D8 - 4];
    Ref _1D8, _1DC, _1E0;
    igU8 _1E4[4];
    Ref _1E8, _1EC;
    igU8 _1F0[4];
    Ref _1F4, _1F8;
};

#define U32_AT(p, o) (*(igU32*)((char*)(p) + (o)))
#define PTR_AT(p, o) (*(void**)((char*)(p) + (o)))

extern "C" void* fn_80103D30() {
    void* o = igObject::operator new(0x208, (igMemoryPool*)0);
    if (o)
        o = fn_80103F48(o);
    /* As retail, the slot is read even when the allocation failed. */
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    fn_80103D94(o, 1);
    return result;
}

extern "C" void* fn_80103D94(void* self, igS32 flags) {
    if (self) {
        Refs* o = (Refs*)self;
        o->vt = lbl_80216B18;
        o->_1F8.~Ref();
        o->_1F4.~Ref();
        o->_1EC.~Ref();
        o->_1E8.~Ref();
        o->_1E0.~Ref();
        o->_1DC.~Ref();
        o->_1D8.~Ref();
        fn_80100A9C(self, 0);
        if ((igS16)flags > 0)
            __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" void* fn_80103F48(void* self) {
    __ct__8igObjectFv(self);
    PTR_AT(self, 0) = lbl_8021DCA8;
    U32_AT(self, 0x1C) = 0;
    PTR_AT(self, 0) = lbl_80216578;
    U32_AT(self, 0x20) = 0;
    U32_AT(self, 0x24) = 0;
    U32_AT(self, 0x34) = 0;
    U32_AT(self, 0x38) = 0;
    U32_AT(self, 0x3C) = 0;
    U32_AT(self, 0x40) = 0;
    U32_AT(self, 0x44) = 0;
    U32_AT(self, 0x48) = 0;
    U32_AT(self, 0x4C) = 0;
    U32_AT(self, 0x50) = 0;
    U32_AT(self, 0x54) = 0;
    U32_AT(self, 0x58) = 0;
    U32_AT(self, 0x5C) = 0;
    U32_AT(self, 0x60) = 0;
    fn_800A66FC((char*)self + 0x64);
    fn_800A66FC((char*)self + 0xA4);
    U32_AT(self, 0xE8) = 0;
    U32_AT(self, 0xEC) = 0;
    U32_AT(self, 0xF0) = 0;
    U32_AT(self, 0xF4) = 0;
    U32_AT(self, 0xF8) = 0;
    U32_AT(self, 0xFC) = 0;
    U32_AT(self, 0x100) = 0;
    U32_AT(self, 0x104) = 0;
    U32_AT(self, 0x108) = 0;
    U32_AT(self, 0x10C) = 0;
    fn_800A66FC((char*)self + 0x110);
    U32_AT(self, 0x150) = 0;
    fn_800A66FC((char*)self + 0x158);
    fn_800A66FC((char*)self + 0x198);
    PTR_AT(self, 0) = lbl_80216B18;
    U32_AT(self, 0x1D8) = 0;
    U32_AT(self, 0x1DC) = 0;
    U32_AT(self, 0x1E0) = 0;
    U32_AT(self, 0x1E8) = 0;
    U32_AT(self, 0x1EC) = 0;
    U32_AT(self, 0x1F4) = 0;
    U32_AT(self, 0x1F8) = 0;
    return self;
}
