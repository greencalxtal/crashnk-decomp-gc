// REL unit .text 0x3F4F4..0x3F580 (inside auto/tu_03f378):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_4ED8[];
    void fn_1_1A0970(void*, void*);
    void fn_1_3F580(void);
    void fn_1_3F7C0(void);
    void fn_1_3F840(void);
    void fn_1_3F8A0(void);
    void fn_1_3F960(void);
    void fn_1_3F998(void);
}

extern "C" void fn_1_3F4F4(void) {
    char* p = lbl_1_data_4ED8;
    fn_1_1A0970(fn_1_3F580, p + 0xCC);
    fn_1_1A0970(fn_1_3F7C0, p + 0xD8);
    fn_1_1A0970(fn_1_3F840, p + 0xE8);
    fn_1_1A0970(fn_1_3F8A0, p + 0xF8);
    fn_1_1A0970(fn_1_3F960, p + 0x108);
    fn_1_1A0970(fn_1_3F998, p + 0x118);
}
