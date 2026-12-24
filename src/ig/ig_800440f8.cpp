// ig unit .text 0x800440F8-0x8004451C
// Engine unit (2 functions): factory and destructor of the 0x10C-byte list
// class with vtable lbl_801F6E28. Equivalent C.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
extern char lbl_801F6E28[];
extern char lbl_801F3138[];
void* fn_800441E0(void* self, short flags);
}

static inline void releaseRef(void* self, igS32 off) {
    igObject* p = FLD(igObject*, self, off);
    if (p)
        p->release();
}

extern "C" igU32 fn_800440F8() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x10C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0x14) = 0;
        FLD(void*, obj, 0x18) = 0;
        FLD(void*, obj, 0x1C) = 0;
        FLD(void*, obj, 0x28) = 0;
        FLD(void*, obj, 0x38) = 0;
        FLD(void*, obj, 0) = lbl_801F6E28;
        FLD(void*, obj, 0x50) = 0;
        FLD(void*, obj, 0x5C) = 0;
        FLD(void*, obj, 0xA8) = 0;
        FLD(void*, obj, 0xAC) = 0;
        FLD(void*, obj, 0xB8) = 0;
        FLD(void*, obj, 0xD0) = 0;
        FLD(void*, obj, 0xDC) = 0;
        FLD(void*, obj, 0x100) = 0;
        FLD(void*, obj, 0x104) = 0;
        FLD(void*, obj, 0x108) = 0;
    }
    igU32 value = FLD(igU32, obj, lbl_802329D0->_390);
    fn_800441E0(obj, 1);
    return value;
}

extern "C" void* fn_800441E0(void* self, short flags) {
    if (self) {
        FLD(void*, self, 0) = lbl_801F6E28;
        releaseRef(self, 0x108);
        releaseRef(self, 0x104);
        releaseRef(self, 0x100);
        releaseRef(self, 0xDC);
        ((igStringRef*)((igU8*)self + 0xD0))->~igStringRef();
        releaseRef(self, 0xB8);
        releaseRef(self, 0xAC);
        releaseRef(self, 0xA8);
        releaseRef(self, 0x5C);
        releaseRef(self, 0x50);
        FLD(void*, self, 0) = lbl_801F3138;
        releaseRef(self, 0x38);
        releaseRef(self, 0x28);
        releaseRef(self, 0x1C);
        releaseRef(self, 0x18);
        ((igStringRef*)((igU8*)self + 0x14))->~igStringRef();
        if (flags > 0)
            __dl__8igObjectFPv(self);
    }
    return self;
}
