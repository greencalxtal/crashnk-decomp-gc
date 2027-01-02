// Engine unit .text 0x800976F4..0x8009777C: resets a holder: calls a virtual
// slot on its object, releases it and clears the cached index (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

struct Holder {
    igU8 _00[0x0C];
    igObject* obj0C; // 0x0C
    igU8 _10[0x14];
    igS32 index24;   // 0x24
};

// Dummy virtuals put call() at retail slot 0x1FC (8 + 4 * 125).
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); \
    virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); \
    virtual void p##8(); virtual void p##9();
struct ObjVt {
    IG_MWCC_VT_HEADER();
    VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f) VD10(g) VD10(h) VD10(i) VD10(j) VD10(k) VD10(l)
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4();
    virtual void call(igS32 index);
};

extern "C" void fn_800976F4(Holder* self) {
    if (self->index24 != -1) {
        if (self->obj0C != 0)
            ((ObjVt*)self->obj0C)->call(self->index24);
    }
    self->index24 = -1;
    if (self->obj0C != 0)
        self->obj0C->release();
    self->obj0C = 0;
}
