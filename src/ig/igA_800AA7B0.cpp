// Engine unit .text 0x800AA7B0..0x800AA7DC: scales the vector at +8..+0x10 of
// self by the scalar at +0x14 and writes the three components to out
// (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

static inline void scale3(igF32* out, igF32 s, igF32 a, igF32 b, igF32 c) {
    out[0] = s * a;
    out[1] = s * b;
    out[2] = s * c;
}

extern "C" void fn_800AA7B0(igF32* self, igF32* out) {
    scale3(out, self[5], self[2], self[3], self[4]);
}
