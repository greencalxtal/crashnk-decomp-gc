// REL unit .text 0xC15BC..0xC15DC (carved from auto/tu_0c0804).
//
// Bit test: the 32-bit mask at +8 against bit `bit`.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" u8 fn_1_C15BC(void* self, int bit) {
    return (*(u32*)((char*)self + 8) & (1u << bit)) != 0;
}
