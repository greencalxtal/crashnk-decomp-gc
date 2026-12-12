// REL unit .text 0x5028..0x5078 (inside auto/tu_004e88): release the list and
// clear the pending state.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_169420(void* list);
extern char lbl_1_bss_48F78[];
}

extern "C" void fn_1_5028(char* self) {
    if (*(unsigned char*)(self + 4) != 0) {
        fn_1_169420(*(void**)lbl_1_bss_48F78);
        *(int*)(self + 0x360) = 0;
        *(unsigned char*)(self + 4) = 0;
    }
}
