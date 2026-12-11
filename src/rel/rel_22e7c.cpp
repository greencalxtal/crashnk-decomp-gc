// REL unit .text 0x22E7C..0x22F00 (inside auto/tu_22d80): destructor: install
// the two base vtables, release the +0x15C/+0x159 members and delete self
// when the flags are positive.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_3254[];
extern char lbl_1_data_328C[];

void fn_1_23FE4(char* obj, int mode);
void fn_1_23CF4(char* obj, int mode);
void fn_80006E00(char* self);

char* fn_1_22E7C(char* self, int flags);
}

char* fn_1_22E7C(char* self, int flags) {
    if (self != 0) {
        *(char**)(self + 0) = lbl_1_data_3254;
        fn_1_23FE4(self + 0x15C, -1);
        fn_1_23CF4(self + 0x159, -1);
        if (self != 0)
            *(char**)(self + 0) = lbl_1_data_328C;
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
