// REL unit .text 0x6BDC..0x6C4C (inside auto/tu_006abc): release the global
// object at bss+0x48BE0 through its owner.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_48BE0;
void fn_1_13B304(void* object, int arg);
}

extern "C" void fn_1_6BDC(void) {
    char* object = lbl_1_bss_48BE0;
    if (object != 0) {
        char* inner = *(char**)object;
        fn_1_13B304(object, -1);
        ((void (*)(void*, void*))(*(void***)inner)[0x2C / 4])(inner, object);
        lbl_1_bss_48BE0 = 0;
    }
}
