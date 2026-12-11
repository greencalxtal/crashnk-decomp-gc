// REL unit .text 0x48A94..0x48B60 (inside auto/tu_048a94):
// registers per-object destructor chains with the data-section table.
// Equivalent: retail keeps the table base in r31 across the calls, GC/2.7
// rematerialises it at each use.

extern "C" {
    extern char lbl_1_data_98D0[];
    void fn_1_1A0970(void*, void*);
    void fn_1_49434(void);
    void fn_1_4949C(void);
    void fn_1_494C8(void);
    void fn_1_494F8(void);
    void fn_1_496B0(void);
    void fn_1_49528(void);
    void fn_1_495D0(void);
    void fn_1_49748(void);
    void fn_1_49760(void);
    void fn_1_49620(void);
}

extern "C" void fn_1_48A94(void) {
    char* p = lbl_1_data_98D0;
    fn_1_1A0970(fn_1_49434, p + 0xCC);
    fn_1_1A0970(fn_1_4949C, p + 0xDC);
    fn_1_1A0970(fn_1_494C8, p + 0xEC);
    fn_1_1A0970(fn_1_494F8, p + 0xFC);
    fn_1_1A0970(fn_1_496B0, p + 0x10C);
    fn_1_1A0970(fn_1_49528, p + 0x11C);
    fn_1_1A0970(fn_1_495D0, p + 0x12C);
    fn_1_1A0970(fn_1_49748, p + 0x13C);
    fn_1_1A0970(fn_1_49760, p + 0x14C);
    fn_1_1A0970(fn_1_49620, p + 0x15C);
}
