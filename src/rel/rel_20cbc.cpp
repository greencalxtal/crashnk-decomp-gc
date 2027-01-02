// REL unit .text 0x20CBC..0x20CF8: initialise a stream request from a value.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" unsigned char fn_1_20E74(void* self, int value);

extern "C" void fn_1_20CBC(char* self, int value) {
    *(int*)self = value;
    *(unsigned char*)(self + 4) = fn_1_20E74(self, value);
    *(unsigned char*)(self + 5) = 0;
}
