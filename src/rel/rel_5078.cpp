// REL unit .text 0x5078..0x50B0 (inside auto/tu_005078): when the pending byte
// at +4 is set, pass the global handle stored at lbl_1_bss_48F78 (its value,
// not its address) to fn_1_1694F8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_48F78;
void fn_1_1694F8(void*);
}

extern "C" void fn_1_5078(char* self) {
    if (*(unsigned char*)(self + 4) != 0) {
        fn_1_1694F8(lbl_1_bss_48F78);
    }
}
