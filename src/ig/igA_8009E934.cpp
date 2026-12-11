// Engine unit .text 0x8009E934..0x8009EA0C: creates an igObject-derived
// instance, reads the context slot at +0x390 through it and destroys the
// temporary through its vtable and the reference at +8 (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern char lbl_802050D8[];
extern char lbl_80205C78[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
void __ct__8igObjectFv(void* self);
}

struct Members {
    igU8 _00[8];
    igRef<igObject> _08;
};

extern "C" void* fn_8009E934() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_80205C78;
        ((Members*)obj)->_08._p = 0;
        *(void**)obj = (void*)lbl_802050D8;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_802050D8;
        *(void**)obj = (void*)lbl_80205C78;
        ((Members*)obj)->_08.~igRef<igObject>();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
