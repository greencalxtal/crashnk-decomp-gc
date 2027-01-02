// Engine unit .text 0x80086E74..0x80086ECC: a field setter and an id reset
// that copies the meta field's id (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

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

struct VGet {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16();
    virtual void* get(); // +0x4C
};

extern "C" void fn_80086E7C(Field* self) {
    fn_80058A64();
    self->_0A = 0;
    void* meta = ((VGet*)self)->get();
    self->id = *(igS32*)((char*)meta + 8);
}
