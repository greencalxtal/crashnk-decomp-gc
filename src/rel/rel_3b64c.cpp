// REL unit .text 0x3B64C..0x3B6C8 (inside auto/tu_03b64c): registers five
// per-object destructor chains with the data-section table.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_4248[];
void fn_1_1A0970(void*, void*);
void fn_1_3EAF0(void);
void fn_1_3EB50(void);
void fn_1_3EBB0(void);
void fn_1_3EBE4(void);
void fn_1_3F00C(void);
}

extern "C" void fn_1_3B64C(void) {
    char* base = lbl_1_data_4248;
    fn_1_1A0970(fn_1_3EAF0, base + 0x594);
    fn_1_1A0970(fn_1_3EB50, base + 0x5A0);
    fn_1_1A0970(fn_1_3EBB0, base + 0x5B0);
    fn_1_1A0970(fn_1_3EBE4, base + 0x5BC);
    fn_1_1A0970(fn_1_3F00C, base + 0x5CC);
}
