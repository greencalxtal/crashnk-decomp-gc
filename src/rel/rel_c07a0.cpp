// REL unit .text 0xC07A0..0xC07C8 (weapons: clear a block of fields).
//
// Stores the two arguments at +0/+4 and clears the words at +8/+0x0C,
// +0x30, +0x80, +0x84 and +0x88.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c07a0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Obj {
    u32 unk0;         // 0x00
    u32 unk4;         // 0x04
    u32 unk8;         // 0x08
    u32 unkC;         // 0x0C
    unsigned char pad10[0x30 - 0x10];
    u32 unk30;        // 0x30
    unsigned char pad34[0x80 - 0x34];
    u32 unk80;        // 0x80
    u32 unk84;        // 0x84
    u32 unk88;        // 0x88
};

extern "C" void* fn_1_C07A0(Obj* self, u32 a, u32 b) {
    self->unk0 = a;
    self->unk4 = b;
    self->unk8 = 0;
    self->unkC = 0;
    self->unk30 = 0;
    self->unk80 = 0;
    self->unk84 = 0;
    self->unk88 = 0;
    return self;
}
