// Engine unit .text 0x800AA7B0..0x800AA7DC: scales the vector at +8..+0x10 of
// self by the scalar at +0x14 and writes the three components to out
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" void fn_800AA7B0(igF32* self, igF32* out) {
    igF32 s = self[5];
    out[0] = s * self[2];
    out[1] = s * self[3];
    out[2] = s * self[4];
}
