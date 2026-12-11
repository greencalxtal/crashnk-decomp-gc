// REL unit .text 0x5AF9C..0x5B004 (inside auto/tu_059fb8): transform a vector
// in place and copy the four scalar lanes out.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_5B004(float* vector, float* other);

extern "C" void fn_1_5AF9C(float* out, float* vector, float* other) {
    fn_1_5B004(vector, other);
    out[0] = vector[0];
    out[4] = vector[4];
    out[5] = vector[5];
    out[6] = vector[6];
    out[7] = vector[7];
}
