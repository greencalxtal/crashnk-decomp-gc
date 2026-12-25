// Engine unit .text 0x80094434..0x80094540: sub-object callback and a
// 0x30-byte object factory (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_802021F8[];
void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
}

struct Sub {
    void** vtable;  // 0x00
};

struct Holder {
    igU8 _00[0x10];
    Sub* p10;  // 0x10
};

struct FactoryObject {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[8];
    igObject* ref10; // 0x10
};

typedef void (*Fn8C)(Sub*);

extern "C" void fn_80094434(Holder* self) {
    Sub* sub = self->p10;
    if (sub != 0)
        ((igObjectVt0*)sub)->v0x08C();
}

extern "C" igS32 fn_8009446C() {
    FactoryObject* obj = (FactoryObject*)__nw__8igObjectFUlP12igMemoryPool(0x30, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_802021F8;
        obj->ref10 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_802021F8;
        if (obj->ref10 != 0)
            obj->ref10->release();
        __dl__8igObjectFPv(obj);
    }
    return value;
}
