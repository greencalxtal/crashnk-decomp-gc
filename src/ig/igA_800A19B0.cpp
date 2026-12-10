// Engine unit .text 0x800A19B0..0x800A1B38: squared-distance bound test against
// an axis-aligned box, box overlap test, and a corner-selector that maps the
// inverted index bits of the argument through fn_800A15E8 and checks the
// result of fn_800AA5C8 (3 functions). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igF32 lbl_801E6FC8;
void fn_800A15E8(igF32* self, igU32 index, igF32* out);
igS32 fn_800AA5C8(void* object, igF32* point);
}

extern "C" igS32 fn_800A19B0(igF32* self, igF32* other) {
    igF32 bound = other[5];
    igF32 acc;
    if (self[2] > self[5]) {
        acc = self[5];
    } else {
        if (bound < lbl_801E6FC8)
            return 0;
        acc = lbl_801E6FC8;
    }
    for (igS32 i = 0; i < 3; i++) {
        igF32 value = other[2 + i];
        igF32 low = self[2 + i];
        if (value < low) {
            igF32 d = value - low;
            acc += d * d;
        } else {
            igF32 high = self[5 + i];
            if (high < value) {
                igF32 d = value - high;
                acc += d * d;
            }
        }
    }
    return acc <= bound * bound;
}

extern "C" igS32 fn_800A1A44(igF32* self, igF32* other) {
    if (other[2] > self[5] || self[2] > other[5] ||
        other[3] > self[6] || self[3] > other[6] ||
        other[4] > self[7] || self[4] > other[7])
        return 0;
    return 1;
}

extern "C" igS32 fn_800A1ACC(igF32* self, void* other) {
    if (self[2] > self[5])
        return 0;
    igF32 corner[3];
    igU32 index = (~*(igU32*)((char*)other + 0x18)) & 7;
    fn_800A15E8(self, index, corner);
    return fn_800AA5C8(other, corner) == 2;
}
