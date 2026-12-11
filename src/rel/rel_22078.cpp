// REL unit .text 0x22078..0x22104 (inside auto/tu_21f78): clear the 0x28
// 0x14-byte entries at lbl_1_bss_7180, set two counters and fill the 0x1B
// entries at lbl_1_bss_74A0 from four float constants.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern float lbl_1_rodata_14068[];
extern char lbl_1_bss_7180[];
extern char lbl_1_bss_74A0[];

void fn_1_22078();
}

void fn_1_22078() {
    for (int i = 0; i < 0x28; i++)
        *(int*)(lbl_1_bss_7180 + i * 0x14) = 0;
    *(int*)(lbl_1_bss_7180 + 0x2A8) = 1;
    *(int*)(lbl_1_bss_7180 + 0x2AC) = 0x15;
    float f3 = lbl_1_rodata_14068[0];
    float f2 = lbl_1_rodata_14068[1];
    float f1 = lbl_1_rodata_14068[2];
    float f0 = lbl_1_rodata_14068[3];
    for (int i = 0; i < 0x1B; i++) {
        char* p = lbl_1_bss_74A0 + i * 0x14;
        *(float*)(p + 0) = f3;
        *(float*)(p + 4) = f2;
        *(float*)(p + 8) = f3;
        *(float*)(p + 0xC) = f1;
        *(float*)(p + 0x10) = f0;
    }
}
