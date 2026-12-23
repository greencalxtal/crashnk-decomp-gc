// Engine unit .text 0x800ACE84..0x800ACECC: stores a constant float at +0x14,
// tests it against another constant, and copies three floats out
// (3 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igF32 lbl_801E714C;
extern igF32 lbl_801E7128;
}

extern "C" void fn_800ACE84(void* self) {
    *(igF32*)((char*)self + 0x14) = lbl_801E714C;
}

extern "C" igS32 fn_800ACE94(void* self) {
    return *(igF32*)((char*)self + 0x14) < lbl_801E7128;
}

// At optimization level 1 (retail scheduling: loads x/y, stores x, loads z).
#pragma optimization_level 1
extern "C" void fn_800ACEB0(igF32* self, igF32* out) {
    igF32 a = self[2];
    igF32 b = self[3];
    out[0] = a;
    igF32 c = self[4];
    out[1] = b;
    out[2] = c;
}
#pragma optimization_level 4
