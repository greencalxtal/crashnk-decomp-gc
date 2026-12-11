// REL unit .text 0x26078..0x260C4 (inside auto/tu_25f78): advance a timer by
// the frame delta and clamp it at 1000.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;

void fn_1_260C4(char* self);

void fn_1_26078(char* self);
}

void fn_1_26078(char* self) {
    *(int*)(self + 8) += *(int*)(*(char**)(*(char**)&lbl_1_bss_84C0 + 4) + 8);
    if (*(unsigned int*)(self + 8) > 1000)
        fn_1_260C4(self);
}
