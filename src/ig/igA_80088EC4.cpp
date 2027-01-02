// Engine unit .text 0x80088EC4..0x80088F64: a two-flag lazy-init guard and a
// teardown that clears the cached object when a type check fails (2
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"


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

// Vptr at +0; meta() is the slot at +0x4C (index 17).
struct IgA88F08 {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16();
    virtual void* meta();
};

extern "C" void fn_80088F08(void* self) {
    void* meta = ((IgA88F08*)self)->meta();
    if (fn_8005645C(meta, 1) == 0)
        lbl_802392F8 = 0;
    fn_80058A5C(self);
}
