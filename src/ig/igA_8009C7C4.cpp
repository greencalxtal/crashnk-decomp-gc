// Engine unit .text 0x8009C7C4..0x8009C7FC: passes the pointer at +0x10 to
// fn_8005A814 together with self, then releases self through fn_80058A5C
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void fn_8005A814(void* self, void* object);
void fn_80058A5C(void* self);
}

extern "C" void fn_8009C7C4(void* self) {
    fn_8005A814(self, *(void**)((char*)self + 0x10));
    fn_80058A5C(self);
}
