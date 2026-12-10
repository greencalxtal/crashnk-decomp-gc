// REL unit .text 0x187064..0x18706C: stores the byte argument at +32
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_187064(void* p, unsigned char v) {
    *(unsigned char*)((char*)p + 32) = v;
}
