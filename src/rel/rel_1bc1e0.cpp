// REL unit .text 0x1BC1E0..0x1BC1E8 (carved from auto/tu_1bb4c4).
//
// Byte getter of the object at +0x1C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" u8 fn_1_1BC1E0(void* self) {
    return *(u8*)((char*)self + 0x1C);
}
