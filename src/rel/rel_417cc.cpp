// REL unit .text 0x417CC..0x418B8 (inside auto/tu_0417cc): registers twelve
// per-object destructor chains with the data-section table at a 0x10 stride.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_5300[];
void fn_1_1A0970(void*, void*);
void fn_1_82B54(void);
void fn_1_418B8(void);
void fn_1_419AC(void);
void fn_1_41900(void);
void fn_1_41AC4(void);
void fn_1_41A58(void);
void fn_1_419F0(void);
void fn_1_41B50(void);
void fn_1_41B90(void);
void fn_1_41F80(void);
void fn_1_421C8(void);
void fn_1_42308(void);
}

extern "C" void fn_1_417CC(void) {
    char* p = lbl_1_data_5300 + 0xC0;
    fn_1_1A0970(fn_1_82B54, p); p += 0x10;
    fn_1_1A0970(fn_1_418B8, p); p += 0x10;
    fn_1_1A0970(fn_1_419AC, p); p += 0x10;
    fn_1_1A0970(fn_1_41900, p); p += 0x10;
    fn_1_1A0970(fn_1_41AC4, p); p += 0x10;
    fn_1_1A0970(fn_1_41A58, p); p += 0x10;
    fn_1_1A0970(fn_1_419F0, p); p += 0x10;
    fn_1_1A0970(fn_1_41B50, p); p += 0x10;
    fn_1_1A0970(fn_1_41B90, p); p += 0x10;
    fn_1_1A0970(fn_1_41F80, p); p += 0x10;
    fn_1_1A0970(fn_1_421C8, p); p += 0x10;
    fn_1_1A0970(fn_1_42308, p);
}
