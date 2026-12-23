// Engine unit .text 0x80100988..0x80100FE8 (2 functions): instance creation
// (fn_80100988, construct then delete to read the field at meta+0x390) and
// destructor (fn_80100A9C) of the class with vtable lbl_80216578.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_8021DCA8[];
extern "C" char lbl_80216578[];
extern "C" void __ct__8igObjectFv(void* p);
extern "C" void fn_800A66FC(void* p);

struct RefObj {
    igU8 _00[4];
    igS32 _04;
};

struct Handle {
    RefObj* p;
};

static inline void releaseMember(Handle* handle) {
    if (handle) {
        RefObj* p = handle->p;
        if (p) {
            p->_04--;
            if ((p->_04 & 0x7FFFFF) == 0)
                fn_800590E4((igObject*)p);
        }
    }
}

extern "C" void* fn_80100A9C(char* obj, igS16 flag);

extern "C" void* fn_80100988() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x1D8, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021DCA8;
        *(igS32*)(obj + 0x1C) = 0;
        *(void**)obj = lbl_80216578;
        *(igS32*)(obj + 0x20) = 0;
        *(igS32*)(obj + 0x24) = 0;
        *(igS32*)(obj + 0x34) = 0;
        *(igS32*)(obj + 0x38) = 0;
        *(igS32*)(obj + 0x3C) = 0;
        *(igS32*)(obj + 0x40) = 0;
        *(igS32*)(obj + 0x44) = 0;
        *(igS32*)(obj + 0x48) = 0;
        *(igS32*)(obj + 0x4C) = 0;
        *(igS32*)(obj + 0x50) = 0;
        *(igS32*)(obj + 0x54) = 0;
        *(igS32*)(obj + 0x58) = 0;
        *(igS32*)(obj + 0x5C) = 0;
        *(igS32*)(obj + 0x60) = 0;
        fn_800A66FC(obj + 0x64);
        fn_800A66FC(obj + 0xA4);
        *(igS32*)(obj + 0xE8) = 0;
        *(igS32*)(obj + 0xEC) = 0;
        *(igS32*)(obj + 0xF0) = 0;
        *(igS32*)(obj + 0xF4) = 0;
        *(igS32*)(obj + 0xF8) = 0;
        *(igS32*)(obj + 0xFC) = 0;
        *(igS32*)(obj + 0x100) = 0;
        *(igS32*)(obj + 0x104) = 0;
        *(igS32*)(obj + 0x108) = 0;
        *(igS32*)(obj + 0x10C) = 0;
        fn_800A66FC(obj + 0x110);
        *(igS32*)(obj + 0x150) = 0;
        fn_800A66FC(obj + 0x158);
        fn_800A66FC(obj + 0x198);
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    fn_80100A9C(obj, 1);
    return result;
}

extern "C" void* fn_80100A9C(char* obj, igS16 flag) {
    if (obj) {
        *(void**)obj = lbl_80216578;
        releaseMember((Handle*)(obj + 0x150));
        releaseMember((Handle*)(obj + 0x10C));
        releaseMember((Handle*)(obj + 0x108));
        releaseMember((Handle*)(obj + 0x104));
        releaseMember((Handle*)(obj + 0x100));
        releaseMember((Handle*)(obj + 0xFC));
        releaseMember((Handle*)(obj + 0xF8));
        releaseMember((Handle*)(obj + 0xF4));
        releaseMember((Handle*)(obj + 0xF0));
        releaseMember((Handle*)(obj + 0xEC));
        releaseMember((Handle*)(obj + 0xE8));
        releaseMember((Handle*)(obj + 0x60));
        releaseMember((Handle*)(obj + 0x5C));
        releaseMember((Handle*)(obj + 0x58));
        releaseMember((Handle*)(obj + 0x54));
        releaseMember((Handle*)(obj + 0x50));
        releaseMember((Handle*)(obj + 0x4C));
        releaseMember((Handle*)(obj + 0x48));
        releaseMember((Handle*)(obj + 0x44));
        releaseMember((Handle*)(obj + 0x40));
        releaseMember((Handle*)(obj + 0x3C));
        releaseMember((Handle*)(obj + 0x38));
        releaseMember((Handle*)(obj + 0x34));
        releaseMember((Handle*)(obj + 0x24));
        releaseMember((Handle*)(obj + 0x20));
        if (obj) {
            *(void**)obj = lbl_8021DCA8;
            releaseMember((Handle*)(obj + 0x1C));
        }
        if (flag > 0)
            __dl__8igObjectFPv((igObject*)obj);
    }
    return obj;
}
