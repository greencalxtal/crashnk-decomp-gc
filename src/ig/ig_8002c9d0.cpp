// ig unit .text 0x8002C9D0-0x8002CA94

#include "ig/ig_driver_db.h"

extern "C" {
extern char lbl_801F3644[];
extern char lbl_801F9E10[];
void* fn_80055B50(void* self);
}

struct RefObject {
    void* vtable;
    igU32 refCount;
    igU32 _08;
    igStringRef string;
    ~RefObject() { vtable = lbl_801F9E10; }
};

extern "C" void* fn_8002C9D0() {
    RefObject* object = (RefObject*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (object != 0) {
        fn_80055B50(object);
        object->vtable = lbl_801F3644;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_801F3644;
        object->~RefObject();
        igObject::operator delete(object);
    }
    return result;
}
