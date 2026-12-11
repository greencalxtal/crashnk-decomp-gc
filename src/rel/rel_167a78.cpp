// REL unit .text 0x167A78..0x167A90: two word setters at +0xD0 and +0xD4 that
// return 1 (the fn_1_144D44 shape with word stores).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_167A78(char* self, int value) {
    *(int*)(self + 0xD0) = value;
    return 1;
}

extern "C" int fn_1_167A84(char* self, int value) {
    *(int*)(self + 0xD4) = value;
    return 1;
}
