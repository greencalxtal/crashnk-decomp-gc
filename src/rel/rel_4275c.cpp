// REL unit .text 0x4275C..0x427D8 (inside auto/tu_042728):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_5660[];
    void fn_1_1A0970(void*, void*);
    void fn_1_427D8(void);
    void fn_1_4280C(void);
    void fn_1_429CC(void);
    void fn_1_42C9C(void);
    void fn_1_42B6C(void);
}

extern "C" void fn_1_4275C(void) {
    char* p = lbl_1_data_5660;
    fn_1_1A0970(fn_1_427D8, p + 0xBC);
    fn_1_1A0970(fn_1_4280C, p + 0xCC);
    fn_1_1A0970(fn_1_429CC, p + 0xD8);
    fn_1_1A0970(fn_1_42C9C, p + 0xE4);
    fn_1_1A0970(fn_1_42B6C, p + 0xF4);
}
