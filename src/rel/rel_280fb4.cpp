// REL unit .text 0x280FB4..0x280FBC: returns the float at +8
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" float fn_1_280FB4(void* p) {
    return *(float*)((char*)p + 8);
}
