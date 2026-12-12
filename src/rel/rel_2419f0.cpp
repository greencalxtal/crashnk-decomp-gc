// REL unit .text 0x2419F0..0x241A70 (inside auto/tu_2418f4): build a string
// from the two virtual values (slots 0x20 and 0x1C) and store its length.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_rodata_17E38[];

void fn_1_23939C(char* buf, char* fmt, ...);
int fn_1_23960C(char* buf);

void fn_1_2419F0(char* self);
}

void fn_1_2419F0(char* self) {
    int a = (*(int (**)(char*))(*(char**)self + 0x20))(self);
    int b = (*(int (**)(char*))(*(char**)self + 0x1C))(self);
    char buf[0xD8];
    fn_1_23939C(buf, lbl_1_rodata_17E38, b, a);
    *(int*)(self + 0x14) = fn_1_23960C(buf);
}
