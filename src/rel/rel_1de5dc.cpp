// REL unit .text 0x1DE5DC..0x1DE670 (VV rendering: subsystem init forwarders).
//
// The tail of the original TU (fn_1_1DE670, an igObject factory) stays in
// auto/tu_1de670.cpp. Types and names are local placeholders: only offsets and
// call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern char lbl_1_data_28900[];

extern "C" {
void fn_1_1DECC0();
void fn_1_1DE890();
void fn_1_1DFC0C();
void fn_1_1DF96C();
void fn_1_1DF70C();
void fn_1_1DF1AC();
void fn_1_1DFF20();
u32 fn_80054328(void* a, void* b, void* c, int n);
extern u32 lbl_1_bss_55100;

void fn_1_1DE5DC(void) {
    fn_1_1DECC0();
    fn_1_1DE890();
    fn_1_1DFC0C();
    fn_1_1DF96C();
    fn_1_1DF70C();
    fn_1_1DF1AC();
    fn_1_1DFF20();
}

u32 fn_1_1DE614(void) {
    char* base = lbl_1_data_28900;
    if (lbl_1_bss_55100 == 0) {
        lbl_1_bss_55100 = fn_80054328(base + 0xB0, base + 0x58, base + 0x84, 0xB);
    }
    return lbl_1_bss_55100;
}
}
