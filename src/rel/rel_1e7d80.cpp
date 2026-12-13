// REL unit .text 0x1E7D80..0x1E7D94 (fn_1_1E7D80): write the unit
// float pair (1.0f, 1.0f) through the output pointer. Verified
// against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef float f32;

extern "C" void fn_1_1E7D80(f32* arg1) {
    arg1[0] = 1.0f;
    arg1[1] = 1.0f;
}
