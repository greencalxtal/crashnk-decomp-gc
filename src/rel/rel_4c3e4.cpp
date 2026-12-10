// REL unit .text 0x4C3E4..0x4C3F0: copies the word at +4 to +8
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_4C3E4(void* a) {
    *(int*)((char*)a + 8) = *(int*)((char*)a + 4);
}
