// REL unit .text 0x23F8C..0x23FE4 (inside auto/tu_23e94): fetch the boot
// manager at lbl_1_bss_730+0x54 into +4, clear the two flags and notify.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_730;

char* fn_1_136A10(char* arg, int mode);
void fn_1_136548();

char* fn_1_23F8C(char* self);
}

char* fn_1_23F8C(char* self) {
    *(char**)(self + 4) = fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 0);
    *(unsigned char*)(self + 0) = 0;
    *(unsigned char*)(self + 1) = 0;
    fn_1_136548();
    return self;
}
