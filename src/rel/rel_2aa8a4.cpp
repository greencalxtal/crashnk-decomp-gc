// REL unit .text 0x2AA8A4..0x2AA8AC: stores the byte argument at +20
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_2AA8A4(void* p, unsigned char v) {
    *(unsigned char*)((char*)p + 20) = v;
}
