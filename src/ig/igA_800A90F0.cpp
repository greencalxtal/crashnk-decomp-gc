// Engine unit .text 0x800A90F0..0x800A91D0: factory for the 0x38-byte object
// with the lbl_80207630 vtable; returns the context field at +0x390 and
// destroys the temporary (base vtable chain, string member at +12)
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_80207630[];
extern char lbl_80207790[];
extern char lbl_801F9E10[];
extern void* fn_80055B50(void* self);
}

struct RefObject {
    void* vtable;
    igU32 refCount;
    igU32 _08;
    igStringRef string;
};

extern "C" void* fn_800A90F0() {
    RefObject* object = (RefObject*)igObject::operator new(0x38, (igMemoryPool*)0);
    if (object != 0) {
        fn_80055B50(object);
        object->vtable = lbl_80207790;
        object->vtable = lbl_80207630;
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    if (object != 0) {
        // inlined destructor chain: every base level tests `this` again
        object->vtable = lbl_80207630;
        if (object != 0) {
            object->vtable = lbl_80207790;
            if (object != 0) {
                object->vtable = lbl_801F9E10;
                object->string.~igStringRef();
            }
        }
        igObject::operator delete(object);
    }
    return result;
}
