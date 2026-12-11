// REL unit .text 0x235838..0x235898 (inside auto/tu_2355c8): construct this
// 0x34-byte object with the vtable at +0, a base call and three zeroed fields.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_60ED8;
extern char lbl_1_data_33F40[];

void fn_1_2347AC(char* self, char* arg1, char* arg2);

char* fn_1_235838(char* self, char* arg);
}

char* fn_1_235838(char* self, char* arg) {
    fn_1_2347AC(self, lbl_1_bss_60ED8, arg);
    *(char**)(self + 0) = lbl_1_data_33F40;
    *(int*)(self + 0x28) = 0;
    *(int*)(self + 0x2C) = 0;
    *(int*)(self + 0x30) = 0x80000000;
    return self;
}
