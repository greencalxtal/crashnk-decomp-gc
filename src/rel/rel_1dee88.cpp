// REL unit .text 0x1DEE88..0x1DEEE4 (VV rendering: lazy meta-name table).
//
// The rest of the original TU (fn_1_1DEEE4, fn_1_1DEF98) stays in
// auto/tu_1deee4.cpp. Type and member names are local placeholders: only
// offsets and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern char lbl_1_data_28900[];

extern "C" {
u32 fn_80054328(void* a, void* b, void* c, int n);
extern u32 lbl_1_bss_5512C;

u32 fn_1_1DEE88(void) {
    char* base = lbl_1_data_28900;
    if (lbl_1_bss_5512C == 0) {
        lbl_1_bss_5512C = fn_80054328(base + 0xB0, base + 0x1EC, base + 0x200, 5);
    }
    return lbl_1_bss_5512C;
}
}
