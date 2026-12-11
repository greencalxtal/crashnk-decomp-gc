// REL unit .text 0x76AE8..0x76B30 (inside auto/tu_075ed8): pick one of four
// descriptor pointers from the state object at lbl_1_bss_27C0 (+0x54/+0x58),
// defaulting to lbl_1_data_E640+4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_27C0;
extern char lbl_1_data_E640[];

char* fn_1_76AE8();
}

char* fn_1_76AE8() {
    char* base = lbl_1_data_E640;
    char* def = base + 4;
    int a = *(int*)(lbl_1_bss_27C0 + 0x54);
    if (a == 4)
        return base + 0x48;
    if (a >= 4)
        return def;
    if (a != 0)
        return def;
    if (*(int*)(lbl_1_bss_27C0 + 0x58) != 4)
        return def;
    return base + 0x24;
}
