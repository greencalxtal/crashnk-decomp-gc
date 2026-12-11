// REL unit .text 0xE384..0xE3C4 (inside auto/tu_00e34c): release the two
// resources held at +8/+0x10 and +4/+0xC.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_F31C(void* object, void* owner);
void fn_1_EEF4(void* object, void* owner);
}

extern "C" void fn_1_E384(char* self) {
    fn_1_F31C(*(void**)(self + 0x8), *(void**)(self + 0x10));
    fn_1_EEF4(*(void**)(self + 0x4), *(void**)(self + 0xC));
}
