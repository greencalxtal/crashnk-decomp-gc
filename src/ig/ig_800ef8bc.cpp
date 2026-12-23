// Engine unit .text 0x800EF8BC..0x800EF9AC: retrieveVTablePointer for the
// 0x3C-byte class with the lbl_802139B4 vtable (two object refs at +0xC/+0x10).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802139B4[];
void __ct__8igObjectFv(void* self);
}

struct Ref {
    igObject* object;
    ~Ref() {
        igObject* o = object;
        if (o != 0) {
            o->_refCount--;
            if ((o->_refCount & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct RefObject {
    void* vtable;
    igU32 refCount;
    igU32 _08;
    Ref m0C;
    Ref m10;
};

extern "C" void* fn_800EF8BC() {
    RefObject* object = (RefObject*)igObject::operator new(0x3C, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        object->vtable = lbl_802139B4;
        object->m0C.object = 0;
        object->m10.object = 0;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_802139B4;
        object->m10.~Ref();
        object->m0C.~Ref();
        igObject::operator delete(object);
    }
    return result;
}
