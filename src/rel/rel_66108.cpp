// REL unit .text 0x66108..0x6614C: runs two (self, name) calls in sequence
// and ignores both results. Near variant of fn_1_A4924 (rel/rel_a48a0.cpp),
// which tests the first call's u8 result before running the second.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_55FD8(void* self, void* name);
extern "C" void fn_1_661D4(void* self, void* name);

extern "C" void fn_1_66108(void* self, void* name) {
    fn_1_55FD8(self, name);
    fn_1_661D4(self, name);
}
