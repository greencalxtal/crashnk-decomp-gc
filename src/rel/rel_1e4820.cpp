// REL unit .text 0x1E4820..0x1E4830: difference of the first halfwords.
// Names are placeholders: only the offsets are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_1E4820(unsigned short* a, unsigned short* b) {
    return *a - *b;
}
