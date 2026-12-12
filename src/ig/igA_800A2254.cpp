// Engine unit .text 0x800A2254..0x800A22E0: box/vector helpers - fills two
// 3-float groups from one constant, compares two components, and scales the
// sum of two 3-float groups into an output vector (3 functions).
// Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct FloatBox {
    igU8 _00[8];
    igF32 _08;
    igF32 _0C;
    igF32 _10;
    igF32 _14;
    igF32 _18;
    igF32 _1C;
};

extern "C" {
extern igF32 __float_max;
extern igF32 lbl_801E6FD0;
}

extern "C" void fn_800A2254(FloatBox* box) {
    igF32 value = __float_max;
    box->_10 = value;
    box->_0C = value;
    box->_08 = value;
    value = -__float_max;
    box->_1C = value;
    box->_18 = value;
    box->_14 = value;
}

extern "C" igS32 fn_800A2280(FloatBox* box) {
    return box->_08 > box->_14;
}

// At optimization level 1, b-group products first (retail order).
#pragma optimization_level 1
extern "C" void fn_800A2298(FloatBox* box, igF32* out) {
    igF32 scale = lbl_801E6FD0;
    igF32 x = scale * box->_14 + scale * box->_08;
    igF32 y = scale * box->_18 + scale * box->_0C;
    igF32 z = scale * box->_1C + scale * box->_10;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
#pragma optimization_level 4
