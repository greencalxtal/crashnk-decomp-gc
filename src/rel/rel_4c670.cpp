// REL unit .text 0x4C670..0x4C6EC (inside auto/tu_04c5a4): flush the pending
// manager state, open the stream lazily and grow it when it overflows.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_7178;
extern char* lbl_1_bss_12464;
void fn_1_20AF8(void* manager);
void fn_1_4CB88(char* self);
unsigned fn_1_4CBAC(void* stream);
void fn_1_4CB10(void* stream);
void fn_1_4CC70(void* manager, int arg);
}

extern "C" void fn_1_4C670(char* self) {
    fn_1_20AF8(lbl_1_bss_7178);
    if (*(unsigned char*)(self + 0x4) == 0) {
        fn_1_4CB88(self);
    }
    if (fn_1_4CBAC(self) > *(unsigned*)(self + 0x24)) {
        fn_1_4CB10(self);
        fn_1_4CC70(lbl_1_bss_12464, 1);
    }
}
