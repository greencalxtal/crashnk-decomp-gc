// REL unit .text 0x1F4BBC..0x1F4BC4: stores the float argument at +20
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_1F4BBC(void* p, float v) {
    *(float*)((char*)p + 20) = v;
}
