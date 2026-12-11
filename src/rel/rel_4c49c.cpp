// REL unit .text 0x4C49C..0x4C518 (inside auto/tu_4c3e4): destructor: install
// the three base vtables at +0x14 and delete self when the flags are positive.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_AAC0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];

void fn_80006E00(char* self);

char* fn_1_4C49C(char* self, int flags);
}

char* fn_1_4C49C(char* self, int flags) {
    if (self != 0) {
        if (self + 0x14 != 0) {
            *(char**)(self + 0x14) = lbl_1_data_AAC0;
            if (self + 0x14 != 0) {
                *(char**)(self + 0x14) = lbl_1_data_BE0;
                if (self + 0x14 != 0)
                    *(char**)(self + 0x14) = lbl_1_data_C10;
            }
        }
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
