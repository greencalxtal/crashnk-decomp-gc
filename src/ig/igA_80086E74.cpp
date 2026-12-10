// Engine unit .text 0x80086E74..0x80086ECC: a field setter and an id reset
// that copies the meta field's id (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" void fn_80058A64();

/* Meta field object: id at +8, mirror id at +0xA. */
struct Field {
    igU8 _00[8];
    igS16 id;       // 0x08
    igS16 _0A;      // 0x0A
};

extern "C" void fn_80086E74(Field* self, igS16 value) {
    self->_0A = value;
}

extern "C" void fn_80086E7C(Field* self) {
    fn_80058A64();
    self->_0A = 0;
    void* meta = ((void* (*)(void*))VT(self)[0x4C / 4])(self);
    self->id = *(igS32*)((char*)meta + 8);
}
