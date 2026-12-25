// ig unit .text 0x80048310-0x800483D4
// Engine unit: factory for the 0x34-byte object with the lbl_801F7F98 vtable;
// returns the context field at +0x390 and destroys the temporary (fn_80048310).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F7F98[];
extern char lbl_801F9E10[];
extern void* fn_80055B50(void* self);
}

struct RefObject48310 {
    void* vtable;
    igU32 refCount;
    igU32 _08;
    igStringRef string;
    ~RefObject48310() { vtable = lbl_801F9E10; }
};

extern "C" void* fn_80048310() {
    RefObject48310* object = (RefObject48310*)igObject::operator new(0x34, (igMemoryPool*)0);
    if (object != 0) {
        fn_80055B50(object);
        object->vtable = lbl_801F7F98;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        object->vtable = lbl_801F7F98;
        object->~RefObject48310();
        igObject::operator delete(object);
    }
    return result;
}
