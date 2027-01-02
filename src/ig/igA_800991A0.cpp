// Engine unit .text 0x800991A0..0x80099260: three methods of a 0x28-byte
// object: install a callback at 0x34 of a global, initialise the 0x14..0x24
// words after the base call, and a release method that calls virtual slot
// 0x4C and clears a global when fn_8005645C reports zero
// (3 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

extern "C" {
extern void* lbl_8023970C;
extern void* lbl_80239700;
void fn_800C1AB8();
void fn_80058A58(void*);
void fn_80058A5C(void*);
int fn_8005645C(void*, int);
}

struct Global34 {
    igU8 _00[0x34];
    void* f34; // 0x34
};

struct Self {
    void** vtable; // 0x00
    igU8 _04[0x10];
    igS32 f14;     // 0x14
    igS32 f18;     // 0x18
    igS32 f1C;     // 0x1C
    igU8 _20[0x04];
    igS32 f24;     // 0x24
};

extern "C" void fn_800991A0() {
    ((Global34*)lbl_8023970C)->f34 = (void*)fn_800C1AB8;
}

extern "C" void fn_800991BC(Self* self) {
    fn_80058A58(self);
    self->f14 = 3;
    self->f18 = 0;
    self->f1C = 2;
    self->f24 = 2;
}

// Slot 0x4C of the vtable (8 + 4 * 17 dummies).
struct V {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07(); virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual igS32 get();
};

extern "C" void fn_80099204(Self* self) {
    igS32 result = ((V*)self)->get();
    if (fn_8005645C((void*)result, 1) == 0)
        lbl_80239700 = 0;
    fn_80058A5C(self);
}
