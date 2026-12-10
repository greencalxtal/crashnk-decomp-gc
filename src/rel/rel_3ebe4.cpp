// REL unit .text 0x3EBE4..0x3EC18: calls fn_1_3E16C on the pointer in
// lbl_1_bss_C50C with argument 0 and returns 1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" {
extern char lbl_1_bss_C50C;
void fn_1_3E16C(void* p, int n);

int fn_1_3EBE4() {
    fn_1_3E16C(*(void**)&lbl_1_bss_C50C, 0);
    return 1;
}
} // extern "C"
