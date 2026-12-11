// REL unit .text 0xD10AC..0xD10B8: stores the constant 1 in the word at +0x88
// (the fn_1_12048 shape with a word store).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_D10AC(char* self) {
    *(int*)(self + 0x88) = 1;
}
