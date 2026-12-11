// REL unit .text 0x49848..0x498C4 (inside auto/tu_049848):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_9B60[];
    void fn_1_1A0970(void*, void*);
    void fn_1_498C4(void);
    void fn_1_49A10(void);
    void fn_1_49B40(void);
    void fn_1_49C70(void);
    void fn_1_49DA0(void);
}

extern "C" void fn_1_49848(void) {
    char* p = lbl_1_data_9B60;
    fn_1_1A0970(fn_1_498C4, p + 0xC0);
    fn_1_1A0970(fn_1_49A10, p + 0xD0);
    fn_1_1A0970(fn_1_49B40, p + 0xE0);
    fn_1_1A0970(fn_1_49C70, p + 0xF0);
    fn_1_1A0970(fn_1_49DA0, p + 0x100);
}
