// REL unit .text 0x1D2B78..0x1D2BE4 (inside auto/tu_1d259c): registers four
// per-object destructor chains with the data-section table at a 0xC stride.

extern "C" {
extern char lbl_1_data_271A8[];
void fn_1_1A0970(void*, void*);
void fn_1_1D23F8(void);
void fn_1_1D259C(void);
void fn_1_1D2620(void);
void fn_1_1D204C(void);
}

extern "C" void fn_1_1D2B78(void) {
    char* p = lbl_1_data_271A8 + 0x648;
    fn_1_1A0970(fn_1_1D23F8, p); p += 0xC;
    fn_1_1A0970(fn_1_1D259C, p); p += 0xC;
    fn_1_1A0970(fn_1_1D2620, p); p += 0xC;
    fn_1_1A0970(fn_1_1D204C, p);
}
