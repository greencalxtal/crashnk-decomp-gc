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

extern "C" void fn_800ACEB0(void* self, igF32* out) {
    out[0] = *(igF32*)((char*)self + 8);
    out[1] = *(igF32*)((char*)self + 12);
    out[2] = *(igF32*)((char*)self + 16);
}
