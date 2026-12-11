// REL unit .text 0x4AC40..0x4ACD8 (inside auto/tu_04ac40):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_9ED0[];
    void fn_1_1A0970(void*, void*);
    void fn_1_4B218(void);
    void fn_1_4ACD8(void);
    void fn_1_4AD98(void);
    void fn_1_4B074(void);
    void fn_1_4B0F8(void);
    void fn_1_4B284(void);
    extern char lbl_1_bss_1153C;
}

extern "C" void fn_1_4AC40(void) {
    char* p = lbl_1_data_9ED0;
    fn_1_1A0970(fn_1_4B218, p + 0xBC);
    fn_1_1A0970(fn_1_4ACD8, p + 0xCC);
    fn_1_1A0970(fn_1_4AD98, p + 0xDC);
    fn_1_1A0970(fn_1_4B074, p + 0xEC);
    fn_1_1A0970(fn_1_4B0F8, p + 0xFC);
    fn_1_1A0970(fn_1_4B284, p + 0x10C);
    lbl_1_bss_1153C = 0;
}
