// REL unit .text 0x2AB91C..0x2AB924: stores the argument at +116
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_2AB91C(void* p, void* v) {
    *(void**)((char*)p + 116) = v;
}
