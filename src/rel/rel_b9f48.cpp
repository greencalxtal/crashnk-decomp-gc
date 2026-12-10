// REL unit .text 0xB9F48..0xB9F50: stores the argument at +176
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_B9F48(void* p, void* v) {
    *(void**)((char*)p + 176) = v;
}
