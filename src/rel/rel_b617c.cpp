// REL unit .text 0xB617C..0xB6188: stores the constant 1 in the byte at +0x45
// (the fn_1_12048 shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_B617C(char* self) {
    *(unsigned char*)(self + 0x45) = 1;
}
