// REL unit .text 0xAEDB0..0xAEE48 (inside auto/tu_ae3fc): set the mode of this
// object when the manager is not in state 7, recording a frame stamp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_27C0;
extern char* lbl_1_bss_84C0;

void fn_1_AEDB0(char* self, int mode);
}

void fn_1_AEDB0(char* self, int mode) {
    *(int*)(self + 8) = 0;
    if (mode == 0) {
        *(int*)(self + 0xC) = 0;
        return;
    }
    int flag = 0;
    if (*(int*)(lbl_1_bss_27C0 + 0x124) != 7 && *(int*)(self + 8) == 0)
        flag = 1;
    if (flag == 0)
        return;
    *(int*)(self + 0x10) = *(int*)(*(char**)(*(char**)&lbl_1_bss_84C0 + 4) + 0xC);
    *(int*)(self + 8) = mode;
    if ((unsigned int)(mode - 0xF) <= 4 || mode == 0x14)
        *(int*)(self + 0xC) = 3;
    else
        *(int*)(self + 0xC) = 1;
}
