// REL unit .text 0xED40..0xED4C: copies the word at +12 of the second argument to +8 of the first
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_ED40(void* a, void* b) {
    *(int*)((char*)a + 8) = *(int*)((char*)b + 12);
}
