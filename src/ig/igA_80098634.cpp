// Engine unit .text 0x80098634..0x80098668: forwards three words of an object
// to fn_800E914C after the caller's first argument (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void fn_800E914C(void*, void*, void*, void*);

struct Self {
    igU8 _00[0x0C];
    void* f0C; // 0x0C
    void* f10; // 0x10
    void* f14; // 0x14
};

extern "C" void fn_80098634(Self* self, void* dst) {
    fn_800E914C(dst, self->f14, self->f0C, self->f10);
}
