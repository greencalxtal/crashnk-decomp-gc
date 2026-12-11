// REL unit .text 0x241B54..0x241BE4 (inside auto/tu_2418f4): construct this
// object, create the shared 0x14-byte entry once and return self.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_349B0[];
extern char* lbl_1_bss_66478;
extern char* lbl_1_bss_66474;

void fn_1_2349E8(char* self);
void fn_1_252A18(char* obj);
char* fn_1_236D64(int a, int b);
char* fn_1_23A598(char* obj);

char* fn_1_241B54(char* self);
}

char* fn_1_241B54(char* self) {
    fn_1_2349E8(self);
    *(char**)(self + 0) = lbl_1_data_349B0;
    fn_1_252A18(self + 0xE0);
    *(unsigned char*)(self + 0xEC) = 0;
    if (lbl_1_bss_66478 == 0) {
        char* p = fn_1_236D64(0x14, 0xD);
        *(int*)(p + 4) = 0x14;
        if (p != 0)
            p = fn_1_23A598(p);
        lbl_1_bss_66478 = p;
        lbl_1_bss_66474 = p;
    }
    return self;
}
