// REL unit .text 0xAE560..0xAE5EC (inside auto/tu_ae3fc): map a name to an
// index in the 0x1D-entry name table, 0x12 for the last name, else -1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_data_10B94[];
extern char lbl_1_data_10E1C[];

int fn_8003D81C(char* a, char* b);

int fn_1_AE560(char* name);
}

int fn_1_AE560(char* name) {
    for (int i = 0; i < 0x1D; i++)
        if (fn_8003D81C(lbl_1_data_10B94[i], name) == 0)
            return i;
    if (fn_8003D81C(lbl_1_data_10E1C, name) == 0)
        return 0x12;
    return -1;
}
