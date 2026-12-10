// REL unit .text 0x23F1D4..0x23F1DC: returns the word at +6328
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_23F1D4(void* p) {
    return *(void**)((char*)p + 6328);
}
