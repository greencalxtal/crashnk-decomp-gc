// REL unit .text 0x145B0..0x145B8: stores the second argument at +8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_145B0(void* arg0, void* arg1) {
    *(void**)((char*)arg0 + 8) = arg1;
}
