// REL unit .text 0x1D4238..0x1D42C4 (inside auto/tu_1d401c):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_27830[];
    void fn_1_1A0970(void*, void*);
    void fn_1_1D3AB0(void);
    void fn_1_1D3B90(void);
    void fn_1_1D3CBC(void);
    void fn_1_1D401C(void);
    void fn_1_1D412C(void);
    void fn_1_1D3FEC(void);
}

extern "C" void fn_1_1D4238(void) {
    char* p = lbl_1_data_27830;
    fn_1_1A0970(fn_1_1D3AB0, p + 0x1D8);
    fn_1_1A0970(fn_1_1D3B90, p + 0x1E4);
    fn_1_1A0970(fn_1_1D3CBC, p + 0x1F4);
    fn_1_1A0970(fn_1_1D401C, p + 0x204);
    fn_1_1A0970(fn_1_1D412C, p + 0x210);
    fn_1_1A0970(fn_1_1D3FEC, p + 0x21C);
}
