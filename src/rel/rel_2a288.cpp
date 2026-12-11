// REL unit .text 0x2A288..0x2A2D8 (inside auto/tu_02a288): register this object
// with the manager once.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_48F78;
void fn_1_1698D0(void* manager, void* object);
}

extern "C" void fn_1_2A288(char* self) {
    if (*(unsigned char*)(self + 0xC) == 0) {
        fn_1_1698D0(lbl_1_bss_48F78, self);
        *(unsigned char*)(self + 0xC) = 1;
    }
}
