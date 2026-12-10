// REL unit .text 0xF7710..0xF7748 (carved from auto/tu_0f71ac).
//
// One-line wrapper: forwards the three arguments to fn_1_901C with two fixed
// callbacks (fn_1_F71AC, fn_1_F75C8) as the middle arguments. Everything else
// of the original TU stays in auto/tu_0f71ac.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0f71ac.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
void fn_1_F71AC();
void fn_1_F75C8();
void fn_1_901C(void* a, void (*first)(), void (*second)(), u32 b, u32 c);

void fn_1_F7710(void* a, u32 b, u32 c) {
    fn_1_901C(a, fn_1_F71AC, fn_1_F75C8, b, c);
}
}
