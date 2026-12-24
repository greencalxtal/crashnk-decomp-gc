// main_rel unit .text 0x135DD4-0x135E54
//
// Two mode setters: store the mode in lbl_1_bss_48B88, reset the helper
// (fn_1_136128), store a timeout in lbl_1_bss_48B8C and return 1.

typedef signed int s32;

extern "C" s32 lbl_1_bss_48B88;
extern "C" s32 lbl_1_bss_48B8C;
extern "C" void fn_1_136128(void);

extern "C" s32 fn_1_135DD4(void) {
    lbl_1_bss_48B88 = 2;
    fn_1_136128();
    lbl_1_bss_48B8C = 0x7530;
    return 1;
}

extern "C" s32 fn_1_135E14(void) {
    lbl_1_bss_48B88 = 1;
    fn_1_136128();
    lbl_1_bss_48B8C = 0x1D4C0;
    return 1;
}
