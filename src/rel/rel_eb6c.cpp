// REL unit .text 0xEB6C..0xEBC4 (inside auto/tu_00eb6c): a resource-table
// teardown and the last-entry accessor.
//
// Flags (cflags_rel, GC/2.7):
//     -O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_EBC4(void);
extern "C" int fn_1_EBA0(char* self);

extern "C" void fn_1_EB6C(char* self) {
    if (*(unsigned*)(self + 0x11944) != 0) {
        fn_1_EBA0(self);
        fn_1_EBC4();
    }
}

extern "C" int fn_1_EBA0(char* self) {
    char* entry = self + (*(int*)(self + 0x11944) - 1) * 0xC;
    return *(int*)(entry + 0xC) + *(int*)(entry + 8);
}
