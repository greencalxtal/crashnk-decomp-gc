// REL unit .text 0x1B1A94..0x1B1AA0 (VV: store a global word).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
extern s32 lbl_1_bss_4CBF0;

void fn_1_1B1A94(s32 v) {
    lbl_1_bss_4CBF0 = v;
}
}
