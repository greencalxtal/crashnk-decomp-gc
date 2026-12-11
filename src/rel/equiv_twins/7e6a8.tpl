//@ group: fn_1_7E6A8
//@ reference: fn_1_7E6A8
// 180 B, 2 copies. Copies five floats: the word at +0 and the four words at
// +0x10..+0x1C. Retail reads them all first (so in-place is safe), stores the
// +0x10 block through frsp (exact for single values) and leaves dead scratch
// stores on its dynamic alloca frame.
#include "rel/twins.h"

extern "C" void ${name}(float* out, float* in) {
    float a0 = in[0];
    float a4 = in[4];
    float a5 = in[5];
    float a6 = in[6];
    float a7 = in[7];
    out[0] = a0;
    out[4] = a4;
    out[5] = a5;
    out[6] = a6;
    out[7] = a7;
}
