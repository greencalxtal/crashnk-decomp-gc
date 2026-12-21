// REL unit .text 0x9E54..0x9E6C: returns 1 when the pointer-sized global at
// lbl_1_bss_2C320 is non-null, else 0 (lwz, then the subic/subfe idiom).
//
// Names are local placeholders: only offsets and the global's symbol are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern void* lbl_1_bss_2C320;

extern "C" int fn_1_9E54(void) {
    return lbl_1_bss_2C320 != 0 ? 1 : 0;
}
