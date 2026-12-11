// REL unit .text 0x6B3CC..0x6B418: calls fn_1_6B550 on the object with every
// index 1..15.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_6B550(void* self, int index);

extern "C" void fn_1_6B3CC(void* self) {
    for (int i = 1; i < 16; i++) {
        fn_1_6B550(self, i);
    }
}
