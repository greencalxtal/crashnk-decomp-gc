// Engine unit .text 0x8008FAF0..0x8008FD3C: a ref-holding getter, a vtable
// forward and a 0x34-byte object factory whose destructor releases six
// references (3 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08[];
extern void* lbl_801FE974[];
extern void* lbl_80200D10[];
extern void* lbl_80200DB0[];
}

// Layout of the 0x34-byte engine object built by fn_8008FB44: igObject
// (vtable + reference count) followed by six owned references.
struct EngineObj34 {
    void** vtable;   // 0x00
    igU32 refCount;  // 0x04
    igU8 _08[0x04];
    igObject* ref0C; // 0x0C
    igObject* ref10; // 0x10
    igU8 _14[0x0C];
    igObject* ref20; // 0x20
    igU8 _24[0x04];
    igObject* ref28; // 0x28
    igObject* ref2C; // 0x2C
    igObject* ref30; // 0x30
};

extern "C" void fn_8008FAF0(igObject** out, EngineObj34* src) {
    igObject* object = src->ref30;
    *out = object;
    if (object != 0)
        object->addRef();
}

extern "C" void fn_8008FB14(EngineObj34* self) {
    igObject* object = self->ref30;
    ((void (*)(igObject*))(*(void***)object)[0x60 / 4])(object);
}

extern "C" igS32 fn_8008FB44() {
    EngineObj34* obj = (EngineObj34*)igObject::operator new(0x34, 0);
    if (obj != 0) {
        ::new ((void*)obj) igObject;
        obj->vtable = lbl_801FEB08;
        obj->vtable = lbl_801FE974;
        obj->vtable = lbl_80200D10;
        obj->ref0C = 0;
        obj->ref10 = 0;
        obj->ref20 = 0;
        obj->ref28 = 0;
        obj->ref2C = 0;
        obj->vtable = lbl_80200DB0;
        obj->ref30 = 0;
    }
    igS32 value = *(igS32*)((char*)obj + lbl_802329D0->_390);
    if (obj != 0) {
        obj->vtable = lbl_80200DB0;
        if (obj->ref30 != 0)
            obj->ref30->release();
        obj->vtable = lbl_80200D10;
        if (obj->ref2C != 0)
            obj->ref2C->release();
        if (obj->ref28 != 0)
            obj->ref28->release();
        if (obj->ref20 != 0)
            obj->ref20->release();
        if (obj->ref10 != 0)
            obj->ref10->release();
        if (obj->ref0C != 0)
            obj->ref0C->release();
        igObject::operator delete(obj);
    }
    return value;
}
