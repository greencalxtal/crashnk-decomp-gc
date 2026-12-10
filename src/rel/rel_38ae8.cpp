// REL unit .text 0x38AE8..0x38B10: forwards self+0x20, the second argument
// and a size of 0x10 to a helper (near copy of fn_1_50B0).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_13A368(void* a, void* b, int size);

extern "C" void fn_1_38AE8(void* self, void* arg1) {
    fn_1_13A368((char*)self + 0x20, arg1, 0x10);
}
