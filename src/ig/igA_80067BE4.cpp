// Engine unit .text 0x80067BE4..0x80067CAC: factory of the stack memory pool
// singleton (1 function). Allocates the pool object, installs its vtable,
// reads the engine context slot at +0x390 through it, releases its stored
// object and frees the pool; returns the slot value.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FC020[];
extern void* lbl_802334E4;

void* fn_8004E088(igS32 size, igS32 align, void* pool);
void fn_8004E0AC(void* p);
void fn_800525D4(void*);

// Unknown memory-pool class; layout read from the retail code.
struct Pool : igObject {
    igU8 _08[0x20];
    igObject* _28;   // 0x28 stored object
};
}

extern "C" igS32 fn_80067BE4() {
    Pool* p = (Pool*)fn_8004E088(0x30, 0, lbl_802334E4);
    if (p) {
        fn_800525D4(p);
        *(void**)p = lbl_801FC020;
        p->_28 = 0;
    }
    igS32 v = *(igS32*)((char*)p + lbl_802329D0->_390);
    if (p) {
        *(void**)p = lbl_801FC020;
        if (p->_28)
            p->_28->release();
        fn_8004E0AC(p);
    }
    return v;
}
