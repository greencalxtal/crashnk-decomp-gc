// REL unit .text 0x214D18..0x214D3C (retail file offset 0x214E14).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Absolute value of a float: fn_1_214D18 is the out-of-line |x| that
// fn_1_214A84 calls at level 4. Retail clears the sign bit by storing the
// float to the stack, read-modify-writing its first byte (rlwimi with a zero
// sign bit, big-endian byte 0) and reloading it. That byte access depends on
// GameCube byte order, so this uses fabsf: the same sign-bit clear, but
// endian-neutral for the little-endian port.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef float f32;

extern "C" f32 fn_1_214D18(f32 x) {
    return fabsf(x);
}
