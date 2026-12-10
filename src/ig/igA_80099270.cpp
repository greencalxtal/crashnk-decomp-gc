// Engine unit .text 0x80099270..0x800992F4: one method of an object: it asks
// the argument object (virtual slot 0x244) for a value with the object's 0x10
// word and stores it at 0xC; when the global at lbl_80239700 is empty it asks
// slot 0x5C for it with a .data argument and stores the result
// (1 function, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239700;
extern char lbl_802038F8[];
}

struct Self {
    void** vtable; // 0x00
    igU8 _04[0x08];
    igS32 f0C; // 0x0C
    igS32 f10; // 0x10
};

extern "C" void fn_80099270(Self* self, void* object) {
    self->f0C = (*(igS32 (**)(void*, igS32))(*(char**)object + 0x244))(object, self->f10);
    if (lbl_80239700 == 0)
        lbl_80239700 = (*(void* (**)(void*, char*))(*(char**)object + 0x5C))(object, lbl_802038F8);
}
