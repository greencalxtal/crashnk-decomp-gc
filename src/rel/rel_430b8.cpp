// REL unit .text 0x430B8..0x43154 (inside auto/tu_042f8c):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_5830[];
    void fn_1_1A0970(void*, void*);
    void fn_1_43154(void);
    void fn_1_43210(void);
    void fn_1_43390(void);
    void fn_1_434D4(void);
    void fn_1_4351C(void);
    void fn_1_4375C(void);
    void fn_1_43A30(void);
}

extern "C" void fn_1_430B8(void) {
    char* p = lbl_1_data_5830;
    fn_1_1A0970(fn_1_43154, p + 0x108);
    fn_1_1A0970(fn_1_43210, p + 0x118);
    fn_1_1A0970(fn_1_43390, p + 0x124);
    fn_1_1A0970(fn_1_434D4, p + 0x130);
    fn_1_1A0970(fn_1_4351C, p + 0x140);
    fn_1_1A0970(fn_1_4375C, p + 0x150);
    fn_1_1A0970(fn_1_43A30, p + 0x160);
}
