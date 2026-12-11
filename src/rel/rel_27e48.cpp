// REL unit .text 0x27E48..0x27ED4 (inside auto/tu_27784c): create a 0x20-byte
// object from the boot manager, optionally fill it, and hand it to
// lbl_1_bss_48F78.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_730;
extern char* lbl_1_bss_48F78;

char* fn_1_136A10(char* arg, int mode);
char* fn_1_27F04(char* object, char* manager, char* self, char* arg);
void fn_1_1698D0(char* manager, char* object);

void fn_1_27E48(char* self, char* arg);
}

void fn_1_27E48(char* self, char* arg) {
    char* manager = fn_1_136A10(*(char**)(lbl_1_bss_730 + 0x54), 1);
    char* result = ((char* (*)(char*, int)) * (void**)((char*)*(void**)manager + 0x1C))(manager, 0x20);
    if (result != 0)
        result = fn_1_27F04(result, manager, self, arg);
    fn_1_1698D0(lbl_1_bss_48F78, result);
}
