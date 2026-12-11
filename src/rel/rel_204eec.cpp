// REL unit .text 0x204EEC..0x204EF8: word setter at +0x7C that returns 1
// (the fn_1_167A78 shape with another offset).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_204EEC(char* self, int value) {
    *(int*)(self + 0x7C) = value;
    return 1;
}
