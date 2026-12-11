// REL unit .text 0xF0FC8..0xF0FD4: stores the constant 1 in the word at +0xA8
// (the fn_1_D10AC shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_F0FC8(char* self) {
    *(int*)(self + 0xA8) = 1;
}
