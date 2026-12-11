// REL unit .text 0x43B80..0x43C0C (inside auto/tu_043b80):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_5BA8[];
    void fn_1_1A0970(void*, void*);
    void fn_1_43C0C(void);
    void fn_1_44230(void);
    void fn_1_45364(void);
    void fn_1_453A4(void);
    void fn_1_45560(void);
    void fn_1_455F4(void);
}

extern "C" void fn_1_43B80(void) {
    char* p = lbl_1_data_5BA8;
    fn_1_1A0970(fn_1_43C0C, p + 0xBC);
    fn_1_1A0970(fn_1_44230, p + 0xC8);
    fn_1_1A0970(fn_1_45364, p + 0xD4);
    fn_1_1A0970(fn_1_453A4, p + 0xE0);
    fn_1_1A0970(fn_1_45560, p + 0xEC);
    fn_1_1A0970(fn_1_455F4, p + 0xFC);
}
