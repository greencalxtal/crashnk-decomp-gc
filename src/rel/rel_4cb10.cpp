// REL unit .text 0x4CB10..0x4CB88 (inside auto/tu_04c6ec): arm the stream
// command block with the static parameters and mark the loader done.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_9550(void* handle, void* block, ...);
extern char lbl_1_bss_28B0[];
extern int lbl_1_data_AAB8;
extern unsigned char lbl_1_data_AABC;
}

extern "C" void fn_1_4CB10(char* arg0) {
    char* block = lbl_1_bss_28B0 + 0x5C;
    *(int*)(block + 8) = lbl_1_data_AAB8;
    fn_1_9550(*(void**)(block + 0x10), block, lbl_1_bss_28B0);
    *(unsigned char*)(lbl_1_bss_28B0 + 0x260) = lbl_1_data_AABC;
    *(int*)(arg0 + 0xC) = 3;
    *(unsigned char*)(arg0 + 4) = 0;
}
