// REL unit .text 0x4C518..0x4C5A4 (inside auto/tu_4c3e4): drive the +0xC state
// against the sound engine mode at lbl_1_bss_28B0+0x60.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_28B0;

void fn_1_4C61C(char* self);
void fn_1_4C670(char* self);
void fn_1_4C6EC(char* self);

void fn_1_4C518(char* self);
}

void fn_1_4C518(char* self) {
    if (*(unsigned char*)(self + 5) != 0) {
        int engine = *(int*)(lbl_1_bss_28B0 + 0x60);
        int state = *(int*)(self + 0xC);
        if (engine == state) {
            switch (engine) {
            case 3:
                fn_1_4C61C(self);
                break;
            case 7:
                fn_1_4C670(self);
                break;
            default:
                *(unsigned char*)(self + 4) = 0;
                break;
            }
        } else if (state == 7 && engine == 3) {
            fn_1_4C6EC(self);
        }
    }
}
