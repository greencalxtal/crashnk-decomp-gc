// REL unit .text 0x59FB0..0x59FB8: stores the argument at +2188
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_59FB0(void* p, void* v) {
    *(void**)((char*)p + 2188) = v;
}
