// REL unit .text 0xEEF4..0xEF18: store the value and hand the pair to the
// next stage.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_EF18(void* self, int value);

extern "C" void fn_1_EEF4(char* self, int value) {
    *(int*)(self + 4) = value;
    fn_1_EF18(self, value);
}
