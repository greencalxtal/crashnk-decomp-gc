// REL unit .text 0x144944..0x14496C (carved from auto/tu_144910).
//
// One call whose result is stored into the first word of the 8-byte
// lbl_1_bss_48ED8 block. The remaining function of the original TU
// (fn_1_144910, a free() wrapper) stays in auto/tu_144910.cpp.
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
extern u32 lbl_1_bss_48ED8;
u32 fn_1_1449E8(void* self, void* a, void* b);

void fn_1_144944(void* self, void* a, void* b) {
    lbl_1_bss_48ED8 = fn_1_1449E8(self, a, b);
}
}
