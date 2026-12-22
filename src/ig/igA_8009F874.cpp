// Engine unit .text 0x8009F874..0x8009F8F0: field accessors - one bit of the
// word at +0x20, and two conversions of the 16-bit id at +0x24 through
// PADControlMotor (3 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igF32 lbl_801E6F98;
extern igU32 PADControlMotor(igU32 id, igU32 arg);
}

extern "C" igU32 fn_8009F874(void* self, igU32 bit) {
    return (*(igU32*)((char*)self + 0x20) >> bit) & 1;
}

extern "C" igU32 fn_8009F884(void* self, igU32 command) {
    return PADControlMotor(*(igU16*)((char*)self + 0x24), command);
}

extern "C" void fn_8009F8A8(void* self, igS32 arg, igF32 value) {
    if (arg == 0)
        PADControlMotor(*(igU16*)((char*)self + 0x24), value != lbl_801E6F98);
}
