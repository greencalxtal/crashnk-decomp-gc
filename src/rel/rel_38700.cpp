// REL unit .text 0x38700..0x38770 (auto/tu_038700).
// Destroys the global boot object at lbl_1_bss_16CB0 (finish with -1, virtual
// slot 0x2C) and clears the global. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_038700.s.
extern "C" {
extern void* lbl_1_bss_16CB0;
void fn_1_685CC(void* object, int value);

void fn_1_38700(void) {
    void* object;
    void* inner;

    if (lbl_1_bss_16CB0 != 0) {
        object = lbl_1_bss_16CB0;
        inner = *(void**)object;
        fn_1_685CC(object, -1);
        (*(void (**)(void*, void*))(*(char**)inner + 0x2C))(inner,
                                                           lbl_1_bss_16CB0);
        lbl_1_bss_16CB0 = 0;
    }
}
}
