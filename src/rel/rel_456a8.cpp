// REL unit .text 0x456A8..0x45734 (inside auto/tu_0456a8):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_6138[];
    void fn_1_1A0970(void*, void*);
    void fn_1_45790(void);
    void fn_1_45D80(void);
    void fn_1_45E98(void);
    void fn_1_45AF4(void);
    void fn_1_45C0C(void);
    void fn_1_45CA4(void);
}

extern "C" void fn_1_456A8(void) {
    char* p = lbl_1_data_6138;
    fn_1_1A0970(fn_1_45790, p + 0x2DC8);
    fn_1_1A0970(fn_1_45D80, p + 0x2DD4);
    fn_1_1A0970(fn_1_45E98, p + 0x2DE0);
    fn_1_1A0970(fn_1_45AF4, p + 0x2DEC);
    fn_1_1A0970(fn_1_45C0C, p + 0x2DF8);
    fn_1_1A0970(fn_1_45CA4, p + 0x2E08);
}
