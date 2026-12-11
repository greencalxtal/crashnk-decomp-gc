// REL unit .text 0x84288..0x842BC (inside auto/tu_084140): bounds-checked
// byte lookup in a 7-wide table.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_84288(char* self, int row, int column);

int fn_1_84288(char* self, int row, int column) {
    if (column <= 0 || column >= 7)
        return 0;
    return *(unsigned char*)(*(char**)(self + 8) + (row - 2) * 7 + column - 1);
}
