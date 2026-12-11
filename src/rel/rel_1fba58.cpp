// REL unit .text 0x1FBA58..0x1FBA64: byte setter at +0x40 that returns 1
// (the fn_1_13BC3C shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" int fn_1_1FBA58(u8* self, u8 value) {
    self[0x40] = value;
    return 1;
}
