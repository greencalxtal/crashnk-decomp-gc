// REL unit .text 0x1D024C..0x1D02B8 (inside auto/tu_1ce55c): registers four
// per-object destructor chains with the data-section table at a 0x10 stride.

extern "C" {
extern char lbl_1_data_26DB8[];
void fn_1_1A0970(void*, void*);
void fn_1_1CF660(void);
void fn_1_1CF998(void);
void fn_1_1CF860(void);
void fn_1_1CF5EC(void);
}

extern "C" void fn_1_1D024C(void) {
    char* p = lbl_1_data_26DB8 + 0x328;
    fn_1_1A0970(fn_1_1CF660, p); p += 0x10;
    fn_1_1A0970(fn_1_1CF998, p); p += 0x10;
    fn_1_1A0970(fn_1_1CF860, p); p += 0x10;
    fn_1_1A0970(fn_1_1CF5EC, p);
}
