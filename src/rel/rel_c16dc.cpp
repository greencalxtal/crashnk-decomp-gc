// REL unit .text 0xC16DC..0xC16EC: clears the words at +8 and +12
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_C16DC(void* p) {
    *(int*)((char*)p + 8) = 0;
    *(int*)((char*)p + 12) = 0;
}
