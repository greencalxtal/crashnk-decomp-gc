// REL unit .text 0x236D24..0x236D64 (carved from auto/tu_236568).
//
// Frees a header: stores 0xDEAEBEEF just before the object and forwards
// (object-0x10, object[+4]+0x10, object[+8]) to fn_1_236F64.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
void fn_1_236F64(void*, u32, u32);

void fn_1_236D24(u32* p) {
    if (p != 0) {
        u32* q = p - 4;
        *q = 0xDEADBEEF;
        fn_1_236F64(q, q[1] + 0x10, q[2]);
    }
}
}
