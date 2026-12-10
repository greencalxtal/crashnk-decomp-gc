// REL unit .text 0x25B76C..0x25B774: returns the byte at +92
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_25B76C(void* p) {
    return *(unsigned char*)((char*)p + 92);
}
