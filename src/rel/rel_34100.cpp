// REL unit .text 0x34100..0x3416C (inside auto/tu_0331a4): register this
// object with the manager at lbl_1_bss_48F78 once, unless the byte at +0x1C
// is already set or the chain reachable through lbl_1_bss_84C0 has its byte
// at +0x3C set.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_48F78;
void fn_1_1698D0(void* manager, void* object);
}

extern "C" void fn_1_34100(char* self) {
    if (*(unsigned char*)(self + 0x1C) == 0 &&
        *(unsigned char*)(*(char**)(lbl_1_bss_84C0 + 0x4) + 0x3C) == 0) {
        fn_1_1698D0(lbl_1_bss_48F78, self);
        *(unsigned char*)(self + 0x1C) = 1;
    }
}
