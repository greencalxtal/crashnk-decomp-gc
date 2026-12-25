// ig unit .text 0x8010E2F8-0x8010E534: constructor probe, destructor and
// constructor of the culling traversal (vtable lbl_80218264).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_8021DCA8[];
extern char lbl_80216578[];
extern char lbl_80218264[];
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void* fn_80100A9C(void* self, igS16 flag);
void fn_800A66FC(void* matrix);
void* fn_8010E35C(void* self, igS16 flag);
igU8* fn_8010E420(igU8* self);
}

typedef igRef<igObject> Ref;

/* The reference members the destructor releases. */
struct Refs {
    void* vt;
    igU8 _04[0x1D8 - 4];
    Ref _1D8;
    igU8 _1DC[0x224 - 0x1DC];
    Ref _224;
};


template <class T>
static inline T load(T& slot) { return slot; }

#pragma auto_inline off // retail calls the constructor and destructor
extern "C" void* fn_8010E2F8() {
    void* o = igObject::operator new(0x230, (igMemoryPool*)0);
    if (o)
        o = fn_8010E420((igU8*)o);
    /* As retail, the slot is read even when the allocation failed. */
    void* result = *(void**)((char*)o + load(lbl_802329D0)->_390);
    fn_8010E35C(o, 1);
    return result;
}

extern "C" void* fn_8010E35C(void* self, igS16 flag) {
    if (self) {
        Refs* o = (Refs*)self;
        o->vt = lbl_80218264;
        o->_224.~Ref();
        o->_1D8.~Ref();
        fn_80100A9C(self, 0);
        if (flag > 0)
            __dl__8igObjectFPv(self);
    }
    return self;
}

static inline void initBase(igU8* self) {
    __ct__8igObjectFv(self);
    *(char**)self = lbl_8021DCA8;
    *(igU32*)(self + 0x1C) = 0;
    *(char**)self = lbl_80216578;
    *(igU32*)(self + 0x20) = 0;
    *(igU32*)(self + 0x24) = 0;
    *(igU32*)(self + 0x34) = 0;
    *(igU32*)(self + 0x38) = 0;
    *(igU32*)(self + 0x3C) = 0;
    *(igU32*)(self + 0x40) = 0;
    *(igU32*)(self + 0x44) = 0;
    *(igU32*)(self + 0x48) = 0;
    *(igU32*)(self + 0x4C) = 0;
    *(igU32*)(self + 0x50) = 0;
    *(igU32*)(self + 0x54) = 0;
    *(igU32*)(self + 0x58) = 0;
    *(igU32*)(self + 0x5C) = 0;
    *(igU32*)(self + 0x60) = 0;
    fn_800A66FC(self + 0x64);
    fn_800A66FC(self + 0xA4);
    *(igU32*)(self + 0xE8) = 0;
    *(igU32*)(self + 0xEC) = 0;
    *(igU32*)(self + 0xF0) = 0;
    *(igU32*)(self + 0xF4) = 0;
    *(igU32*)(self + 0xF8) = 0;
    *(igU32*)(self + 0xFC) = 0;
    *(igU32*)(self + 0x100) = 0;
    *(igU32*)(self + 0x104) = 0;
    *(igU32*)(self + 0x108) = 0;
    *(igU32*)(self + 0x10C) = 0;
    fn_800A66FC(self + 0x110);
    *(igU32*)(self + 0x150) = 0;
    fn_800A66FC(self + 0x158);
    fn_800A66FC(self + 0x198);
}

extern "C" igU8* fn_8010E420(igU8* self) {
    initBase(self);
    *(char**)self = lbl_80218264;
    *(igU32*)(self + 0x1D8) = 0;
    fn_800A66FC(self + 0x1DC);
    *(igU32*)(self + 0x224) = 0;
    return self;
}
