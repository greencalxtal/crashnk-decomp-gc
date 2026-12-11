//@ group: fn_1_2CB00
//@ weapons: allow
//@ reference: fn_1_2CB00
// 23 copies, 172 B, no relocations at all: every copy is the same instruction
// stream. Builds a 0x60-byte aligned stack frame, rounds four floats of the
// input vector and writes a 0x10-byte result to out. The frame writes (two
// 4x4 blocks and a vector) are dead after return but are reproduced here as
// retail performs them; the 0x1C slot is read before it is written, as retail
// does.
#include "rel/twins.h"

struct Eq2CB00Frame {
    u8 pad0[0x10];
    float m[16];    // 0x10
    float v[4];     // 0x50
};

extern "C" void ${name}(float* out, const float* in) {
    volatile Eq2CB00Frame frame;
    float f12 = in[4];
    float f11 = in[5];
    float f10 = in[6];
    float f9 = in[7];
    float f8 = f12;
    float f7 = f11;
    float f6 = f10;
    float f4 = f8;
    float f3 = f7;
    float f2 = f6;
    float f1 = -in[0];
    float f0 = f1;
    float f5 = frame.m[3];       // retail reads the uninitialised 0x1C slot
    out[0] = f4;
    out[1] = f3;
    out[2] = f2;
    frame.m[4] = f12;
    frame.m[5] = f11;
    frame.m[6] = f10;
    frame.m[7] = f9;
    frame.m[12] = f12;
    frame.m[13] = f11;
    frame.m[14] = f10;
    frame.m[15] = f9;
    frame.m[0] = f8;
    frame.m[1] = f7;
    frame.m[2] = f6;
    frame.m[8] = f8;
    frame.m[9] = f7;
    frame.m[10] = f6;
    frame.m[11] = f5;
    frame.v[0] = f4;
    frame.v[1] = f3;
    frame.v[2] = f2;
    frame.v[3] = f1;
    out[3] = f0;
}
