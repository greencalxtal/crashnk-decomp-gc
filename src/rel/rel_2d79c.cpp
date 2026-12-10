// REL unit .text 0x2D79C..0x2D7D0 (carved from auto/tu_02d2d8).
//
// Forwards (a, b->[0x18], c, (u8)d) to fn_1_2B63C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
void fn_1_2B63C(void*, int, int, int);

void fn_1_2D79C(void* a, void* b, int c, u8 d) {
    fn_1_2B63C(a, *(int*)((char*)b + 0x18), c, d);
}
}
