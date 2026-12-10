// Engine unit .text 0x80091438..0x8009157C: a reference assignment and a
// 0x94-byte object factory (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80201350[];
void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
}

struct Holder {
    igU8 _00[0x8C];
    igObject* ref8C;  // 0x8C
};

extern "C" void fn_80091438(Holder* self, igObject* object) {
    if (object != 0)
        object->addRef();
    if (self->ref8C != 0)
        self->ref8C->release();
    self->ref8C = object;
}

extern "C" igS32 fn_800914A8() {
    Holder* obj = (Holder*)__nw__8igObjectFUlP12igMemoryPool(0x94, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_801FEB08;
        *(void**)obj = lbl_801FE974;
        *(void**)obj = lbl_80201350;
        obj->ref8C = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        *(void**)obj = lbl_80201350;
        if (obj->ref8C != 0)
            obj->ref8C->release();
        __dl__8igObjectFPv(obj);
    }
    return value;
}
