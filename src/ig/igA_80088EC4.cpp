// Engine unit .text 0x80088EC4..0x80088F64: a two-flag lazy-init guard and a
// teardown that clears the cached object when a type check fails (2
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
extern igS8 lbl_802392F1;
extern igU8 lbl_802392F0;
extern igObject* lbl_802392F8;
igS32 fn_8005645C(void* meta, igS32 value);
void fn_80058A5C(void* self);
}

extern "C" void fn_80088EC4() {
    if (!lbl_802392F1) {
        lbl_802392F1 = 1;
        lbl_802392F0 = 0;
    }
    if (!lbl_802392F0)
        lbl_802392F0 = 1;
}

extern "C" void fn_80088F08(void* self) {
    void* meta = ((void* (*)(void*))VT(self)[0x4C / 4])(self);
    if (fn_8005645C(meta, 1) == 0)
        lbl_802392F8 = 0;
    fn_80058A5C(self);
}
