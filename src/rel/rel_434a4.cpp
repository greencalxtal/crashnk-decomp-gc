// REL unit .text 0x434A4..0x434D4: calls fn_1_E480 on the pointer stored in the
// global at lbl_1_bss_34B8 and returns 1. Near variant of fn_1_7134, which
// returns 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_E480(void* p);
extern char lbl_1_bss_34B8;

extern "C" int fn_1_434A4() {
    fn_1_E480(*(void**)&lbl_1_bss_34B8);
    return 1;
}
