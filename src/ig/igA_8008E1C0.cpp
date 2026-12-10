// Engine unit .text 0x8008E1C0..0x8008E2D8: attribute registration with one
// field and a reference lookup that copies a temporary into this object (2
// functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239470;
extern char lbl_80200BF8[];
extern void* lbl_802392B8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igS32 fn_8005695C(void* self, void* target);
void fn_80055EF8(igRef<igObject>* out, void* arg);
}

struct Owner {
    igRef<igObject> p00;    // 0x00
};

extern "C" void fn_8008E1C0() {
    igMetaObject* meta = lbl_80239470;
    char* const base = lbl_80200BF8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 1);
    fn_80056738(meta, base + 0x20, base + 0x24, base + 0x28, n);
}

extern "C" void fn_8008E238(Owner* self, void* cls, void* arg) {
    fn_8005695C(arg, lbl_802392B8);
    igRef<igObject> tmp;
    fn_80055EF8(&tmp, arg);
    self->p00._p = tmp._p;
    if (self->p00._p)
        self->p00._p->addRef();
}
