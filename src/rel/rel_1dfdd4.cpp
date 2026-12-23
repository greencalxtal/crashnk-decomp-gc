// REL unit .text 0x1DFDD4..0x1DFE30: lazy meta-name table.

typedef unsigned long u32;

extern "C" {
u32 fn_80054328(void* a, void* b, void* c, int n);
extern char lbl_1_data_28900[];
extern u32 lbl_1_bss_55170;

u32 fn_1_1DFDD4(void) {
    char* base = lbl_1_data_28900;
    if (lbl_1_bss_55170 == 0) {
        lbl_1_bss_55170 = fn_80054328(base + 0x3E8, base + 0x3D8, base + 0x3E0, 2);
    }
    return lbl_1_bss_55170;
}
}
