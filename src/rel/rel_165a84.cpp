// REL unit .text 0x165A84..0x165A90: byte setter at +8 that returns 1
// (the fn_1_13BC3C shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" int fn_1_165A84(u8* self, u8 value) {
    self[8] = value;
    return 1;
}
