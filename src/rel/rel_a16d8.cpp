// REL unit .text 0xA16D8..0xA16E4: stores the constant 1 in the byte at +0x20
// (the fn_1_12048 shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_A16D8(char* self) {
    *(unsigned char*)(self + 0x20) = 1;
}
