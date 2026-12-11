// REL unit .text 0x42F8C..0x42FFC (inside auto/tu_042f8c): registers the
// callback fn_1_42FFC with the global registrar at lbl_1_bss_E78, keyed by the
// string table lbl_1_data_5920 and the manager fetched from lbl_1_bss_730+0x54.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

extern "C" {
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_E78;
extern char lbl_1_data_5920;

void* fn_1_136A10(void*, int);
void fn_1_6DD8(void* g, void* key, void* arg, int a4, int a5, void (*a6)(),
              int a7, int a8, int a9);
void fn_1_42FFC();
}

extern "C" void fn_1_42F8C() {
    void* manager = fn_1_136A10(*(void**)(lbl_1_bss_730 + 0x54), 0);
    fn_1_6DD8(lbl_1_bss_E78, &lbl_1_data_5920, manager, 0, 0, fn_1_42FFC, 0, 0, 0);
}
