// Engine unit .text 0x80097AA4..0x80097C14: factory of a 0x48-byte object
// with four references, returning the default-value slot (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_802030F8[];
}

// Layout of the 0x48-byte engine object: igObject followed by four owned
// references.
struct EngineObj48 {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[0x04];
    igObject* ref0C; // 0x0C
    igU8 _10[0x20];
    igObject* ref30; // 0x30
    igU8 _34[4];
    igObject* ref38; // 0x38
    igU8 _3C[4];
    igObject* ref40; // 0x40
};

extern "C" igS32 fn_80097AA4() {
    EngineObj48* obj = (EngineObj48*)igObject::operator new(0x48, 0);
    if (obj != 0) {
        ::new ((void*)obj) igObject;
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_802030F8;
        obj->ref0C = 0;
        obj->ref30 = 0;
        obj->ref38 = 0;
        obj->ref40 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_802030F8;
        if (obj->ref40 != 0)
            obj->ref40->release();
        if (obj->ref38 != 0)
            obj->ref38->release();
        if (obj->ref30 != 0)
            obj->ref30->release();
        if (obj->ref0C != 0)
            obj->ref0C->release();
        igObject::operator delete(obj);
    }
    return value;
}
