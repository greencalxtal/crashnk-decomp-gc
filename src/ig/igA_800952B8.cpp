// Engine unit .text 0x800952B8..0x800953C0: creates a 0x44-byte object,
// stores its vtable chain, reads the default-value slot, then destroys it
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80202618[];
void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
void __ct__8igObjectFv(void* object);
void __dl__8igObjectFPv(void* object);
}

struct FactoryObject {
    void** vtable;    // 0x00
    igU32 refCount;   // 0x04
    igU8 _08[0x18];
    igObject* ref20;  // 0x20
    igU8 _24[0x1C];
    igObject* ref40;  // 0x40
};

extern "C" igS32 fn_800952B8() {
    FactoryObject* obj = (FactoryObject*)__nw__8igObjectFUlP12igMemoryPool(0x44, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_80202618;
        obj->ref20 = 0;
        obj->ref40 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_80202618;
        if (obj->ref40 != 0)
            obj->ref40->release();
        if (obj->ref20 != 0)
            obj->ref20->release();
        __dl__8igObjectFPv(obj);
    }
    return value;
}
