// REL unit .text 0x4C5A4..0x4C61C (inside auto/tu_04c5a4): when the byte at
// +5 is set, dispatch on the sound engine mode at lbl_1_bss_28B0+0x60:
// mode 7 (with arg1 >= 2) arms the stream via fn_1_4CB10 and clears +5,
// mode 3 opens via fn_1_4CB88.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_28B0;

void fn_1_4CB10(char* self);
void fn_1_4CB88(char* self);
}

extern "C" void fn_1_4C5A4(char* self, int arg1) {
    if (*(unsigned char*)(self + 5) != 0) {
        switch (*(int*)(lbl_1_bss_28B0 + 0x60)) {
        case 3:
            fn_1_4CB88(self);
            break;
        case 7:
            if (arg1 >= 2) {
                fn_1_4CB10(self);
                *(unsigned char*)(self + 5) = 0;
            }
            break;
        }
    }
}
