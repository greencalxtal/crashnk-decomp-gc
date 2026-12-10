// Engine unit .text 0x8008BA24..0x8008BA70: forwards two fields of an object
// (a byte at +0x0C, a word at +0x10) to two callees with the caller's handle
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_800E465C(igS32 handle, igU8 value);
void fn_800E468C(igS32 handle, igS32 value);
}

struct Forwarded {
    igU8 _00[0x0C];
    igU8 byte0C;   // 0x0C
    igU8 _0D[3];
    igS32 word10;  // 0x10
};

extern "C" void fn_8008BA24(Forwarded* self, igS32 handle) {
    fn_800E465C(handle, self->byte0C);
    fn_800E468C(handle, self->word10);
}
