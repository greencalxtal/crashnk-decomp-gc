// REL unit .text 0x1E7258..0x1E7260 (VV: constant getter).
//
// The rest of the original TU stays in auto/tu_1e7260.cpp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
s32 fn_1_1E7258(void) {
    return 1;
}
}
