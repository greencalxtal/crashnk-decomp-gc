// REL unit .text 0x69124..0x69170: calls fn_1_69170 on the object with every
// index 0..2.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_69170(void* self, int index);

extern "C" void fn_1_69124(void* self) {
    for (int i = 0; i < 3; i++) {
        fn_1_69170(self, i);
    }
}
