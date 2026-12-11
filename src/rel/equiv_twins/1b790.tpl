//@ group: fn_1_1B790
//@ reference: fn_1_1B790
// 116 B, 7 copies. Four-float copy: out[0..2] = in[0..2] and out[3] = in[3]
// (the double negations around in[3] cancel). The rest of retail is a 4x4
// matrix built on the stack, never read: every store is below r1 and the one
// load (0x14(r1)) reads a slot nothing wrote, so it is dead.
#include "rel/twins.h"

extern "C" void ${name}(float* out, const float* in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}
