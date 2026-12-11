// REL unit .text 0x23AD74..0x23AD94: initialise a small counted buffer and
// point it at its inline storage.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_23AD74(char* self, unsigned char* src) {
    *(int*)(self + 0) = 0;
    *(int*)(self + 4) = 0;
    *(unsigned char*)(self + 8) = *src;
    *(char**)(self + 8) = self + 4;
}
