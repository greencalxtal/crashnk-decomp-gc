// REL unit .text 0x1BDF4..0x1BDFC: stores the argument at +52
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_1BDF4(void* p, void* v) {
    *(void**)((char*)p + 52) = v;
}
