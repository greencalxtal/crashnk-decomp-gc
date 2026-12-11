// REL unit .text 0x3EBB0..0x3EBE4: calls fn_1_3E16C on the pointer in
// lbl_1_bss_C50C with argument 1 and returns 1 (the fn_1_3EBE4 shape with
// argument 1 instead of 0).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_bss_C50C;
void fn_1_3E16C(void* p, int n);

int fn_1_3EBB0() {
    fn_1_3E16C(*(void**)&lbl_1_bss_C50C, 1);
    return 1;
}
} // extern "C"
