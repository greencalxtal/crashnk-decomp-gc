// Engine unit .text 0x80090BD0..0x80090CD8: creates a 0x20-byte engine
// object, stores its vtable chain and clears two references, reads the
// default-value slot, then destroys it and returns the slot (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80201140[];
void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
}

struct FactoryObject {
    void** vtable;    // 0x00
    igU32 refCount;   // 0x04
    igU8 _08[4];
    igObject* ref0C;  // 0x0C
    igU8 _10[4];
    igObject* ref14;  // 0x14
};

extern "C" igS32 fn_80090BD0() {
    FactoryObject* obj = (FactoryObject*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_80201140;
        obj->ref0C = 0;
        obj->ref14 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_80201140;
        if (obj->ref14 != 0)
            obj->ref14->release();
        if (obj->ref0C != 0)
            obj->ref0C->release();
        __dl__8igObjectFPv(obj);
    }
    return value;
}
