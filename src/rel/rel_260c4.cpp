// REL unit .text 0x260C4..0x26140 (inside auto/tu_0260c4): copy the state word
// into the child at +4, register it once and drop the pending handle.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;
extern char* lbl_1_bss_48F78;
void fn_1_1698D0(void* manager, void* object);
}

extern "C" void fn_1_260C4(char* self) {
    char* child = *(char**)(self + 0x4);
    *(int*)(child + 0xC) = *(int*)(*(char**)(lbl_1_bss_84C0 + 0x4) + 0xC);
    if (*(unsigned char*)(child + 0x10) == 0) {
        fn_1_1698D0(lbl_1_bss_48F78, child);
        *(unsigned char*)(child + 0x10) = 1;
    }
    *(int*)(self + 0x8) = 0;
}
