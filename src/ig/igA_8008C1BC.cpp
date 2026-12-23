// Engine unit .text 0x8008C1BC..0x8008C27C: forwards a stored object through a
// global's vtable and lazily creates that global from the argument (2
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern void* lbl_802393F8;
extern char lbl_80200258[];
}

struct Owner {
    igU8 _00[0x0C];
    void* p0C;      // 0x0C
};

extern "C" void fn_8008C1BC(Owner* self) {
    if (lbl_802393F8)
        ((void (*)(void*, void*))VT(lbl_802393F8)[0x6C / 4])(lbl_802393F8, self->p0C);
}

extern "C" void fn_8008C204(Owner* self, void* arg) {
    if (!lbl_802393F8)
        lbl_802393F8 = ((void* (*)(void*, void*))VT(arg)[0x5C / 4])(arg, lbl_80200258);
    if (lbl_802393F8)
        self->p0C = *(void**)((char*)lbl_802393F8 + 0x14);
}
