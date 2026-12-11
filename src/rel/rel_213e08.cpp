// REL unit .text 0x213E08..0x213E58: when the object is flagged for reset,
// run its two reset steps and clear the flag.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_213FE0(void* self, int mode);
extern "C" void fn_1_214004(void* self);

extern "C" void fn_1_213E08(char* self) {
    if (*(unsigned*)(self + 0x18) & 8) {
        fn_1_213FE0(self, 2);
        fn_1_214004(self);
        *(unsigned*)(self + 0x18) &= ~8u;
    }
}
