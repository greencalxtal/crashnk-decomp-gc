// REL unit .text 0xC15DC..0xC15FC (weapons: bit test in a mask at +0x0C).
//
// Returns the bit `index` of the word at +0x0C as a 0/1 byte.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c15dc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    unsigned char pad0[0x0C];
    u32 mask;         // 0x0C
};

extern "C" u8 fn_1_C15DC(Obj* self, u32 index) {
    return (self->mask & (1u << index)) ? 1 : 0;
}
