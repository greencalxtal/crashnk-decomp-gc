// REL unit .text 0xDF638..0xDF674 (weapons: state flag and query).
//
// Stores 0x7FFFFFFF at +0x88, calls fn_1_CFF2C with the object and
// 0x80000000 (retail keeps that value in r4 from the constant build) and
// returns whether the byte result is nonzero.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0df638.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    unsigned char pad0[0x88];
    u32 unk88;        // 0x88
};

extern "C" {
u8 fn_1_CFF2C(void* self, int flags);

u8 fn_1_DF638(Obj* self) {
    u32 flags = 0x80000000;
    self->unk88 = flags - 1;
    return fn_1_CFF2C(self, flags) != 0;
}
}
