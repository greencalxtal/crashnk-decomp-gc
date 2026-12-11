// Engine unit .text 0x8009A43C..0x8009A4C4: creates the 0x54-byte singleton,
// runs three base constructors, initialises the member at +12 and returns the
// context-dependent field of the object before deleting the temporary
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801FEB08;
extern void* lbl_801FE974;
extern void* lbl_80203BD8;
extern void fn_800A66FC(void* object);
extern void __ct__8igObjectFv(void* self);
}

extern "C" void* fn_8009A43C() {
    igObject* object = (igObject*)igObject::operator new(0x54, (igMemoryPool*)0);
    if (object != 0) {
        __ct__8igObjectFv(object);
        *(void**)object = &lbl_801FEB08;
        *(void**)object = &lbl_801FE974;
        *(void**)object = &lbl_80203BD8;
        fn_800A66FC((char*)object + 12);
    }
    void* result = *(void**)((char*)object + lbl_802329D0->_390);
    igObject::operator delete(object);
    return result;
}
