// REL unit .text 0x137050..0x137090 (tail of auto/tu_136ee0): heap-range
// query and heap check.
//
// fn_1_137050 returns 0x03000000 when the boot flag lbl_1_bss_48BB8 is set,
// else 0x01800000 (the two heap ranges). fn_1_13706C runs OSCheckHeap(0).
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_136ee0.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern unsigned char lbl_1_bss_48BB8;
int OSCheckHeap(int);

int fn_1_137050();
int fn_1_13706C();
}

int fn_1_137050() {
    if (lbl_1_bss_48BB8 != 0)
        return 0x03000000;
    return 0x01800000;
}

int fn_1_13706C() {
    return OSCheckHeap(0);
}
