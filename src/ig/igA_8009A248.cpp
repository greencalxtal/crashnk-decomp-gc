// Engine unit .text 0x8009A248..0x8009A2A0: sends the index at +0x4C (plus 2)
// and the byte at +0x52 to the argument through fn_800E9928/fn_800E3978
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void fn_800E9928(void* object, igS32 index, igU8 value);
void fn_800E3978(void* object, igS32 index, void* data);
}

extern "C" void fn_8009A248(void* self, void* object) {
    igS32 index = *(igS32*)((char*)self + 0x4C);
    fn_800E9928(object, index, *(igU8*)((char*)self + 0x52));
    fn_800E3978(object, index + 2, (char*)self + 0xC);
}
