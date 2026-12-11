// REL unit .text 0x8A878..0x8A930 (inside auto/tu_08a61c): initialise the
// 0x1A-entry array, copy the three header words out of the current 12-byte
// record and reset the manager state.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_1ED2C;
void fn_1_80B18(void* manager);
}

extern "C" void fn_1_8A878(char* self) {
    *(int*)(self + 0xCC) = 3;
    *(int*)(self + 0xC) = *(int*)(self + 0xCC) - 1;
    int index = *(int*)(self + 0xC4);
    *(int*)(self + 0x10) = *(int*)(self + index * 0xC + 0xD8);
    *(int*)(self + 0x14) = *(int*)(self + index * 0xC + 0xD4);
    *(int*)(self + 0x18) = *(int*)(self + index * 0xC + 0xD0);
    for (int i = 0; i < 0x1A; i++) {
        *(int*)(self + 0x3C + i * 4) = 0;
    }
    *(int*)(self + 0xA4) = 0;
    fn_1_80B18(lbl_1_bss_1ED2C);
    *(int*)(self + 0xC8) = -1;
}
