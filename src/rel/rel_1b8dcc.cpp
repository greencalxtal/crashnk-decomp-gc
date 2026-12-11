// REL unit .text 0x1B8DCC..0x1B8E20 (inside auto/tu_1b8c28): fetch the boot
// manager at lbl_1_bss_730+0x54 and forward self to its virtual slot 0x2C.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_730;

char* fn_1_136A10(char* arg, int mode);

void fn_1_1B8DCC(char* self);
}

typedef void (*MethodFn)(char*, char*);

void fn_1_1B8DCC(char* self) {
    char* manager = fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 0);
    (*(MethodFn*)((char*)*(void**)manager + 0x2C))(manager, self);
}
