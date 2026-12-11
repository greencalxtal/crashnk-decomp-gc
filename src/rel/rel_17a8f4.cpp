// REL unit .text 0x17A8F4..0x17A924: move the pending value at bss+0x24 into
// the engine object at +0x3C and clear the three pending slots.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_80232F98;
extern int lbl_1_bss_49158[];
}

extern "C" void fn_1_17A8F4(void) {
    *(int*)(lbl_80232F98 + 0x3C) = lbl_1_bss_49158[0x24 / 4];
    lbl_1_bss_49158[0x24 / 4] = 0;
    lbl_1_bss_49158[0x28 / 4] = 0;
    lbl_1_bss_49158[0x2C / 4] = 0;
}
