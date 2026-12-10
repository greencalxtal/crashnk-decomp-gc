// REL unit .text 0xBB3A0..0xBB4C8 (weapons: bit writes).
//
// Writes the 0xA halfword of the object at +0x40 through fn_1_AA38 with 0x10,
// then writes two bits: the byte at +0xB8 and the 0x80000000 test of the word
// at +0xBC.
//
// The second bit-test expression is written exactly as retail computes it
// ((-x) & ~x) >> 31: the port must keep that predicate.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bb3a0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

struct Stream {
    u32 unk0;         // 0x00
    u8* unk4;         // 0x04
    u32 unk8;         // 0x08
    unsigned char padC[0x10 - 0xC];
    u32 unk10;        // 0x10
};

struct Sub {
    unsigned char pad0[0xA];
    u16 unkA;         // 0x0A
};

struct Obj {
    unsigned char pad0[0x40];
    Sub* unk40;       // 0x40
    unsigned char pad44[0xB8 - 0x44];
    u8 unkB8;         // 0xB8
    unsigned char padB9[0xBC - 0xB9];
    u32 unkBC;        // 0xBC
};

extern "C" {
void fn_1_B6BB8(void* self, void* s);
void fn_1_AA38(void* s, int a, int n);

void fn_1_BB3A0(Obj* self, Stream* s) {
    u32 idx;
    u32 next;
    u32 mask;

    fn_1_B6BB8(self, s);
    fn_1_AA38(s, self->unk40->unkA, 0x10);

    idx = s->unk10;
    next = idx + 1;
    if (next <= s->unk8) {
        s->unk10 = next;
        mask = 1 << (idx & 7);
        if (self->unkB8 != 0)
            s->unk4[idx >> 3] |= mask;
        else
            s->unk4[idx >> 3] &= ~mask;
    }

    idx = s->unk10;
    next = idx + 1;
    if (next <= s->unk8) {
        s->unk10 = next;
        mask = 1 << (idx & 7);
        if ((((-self->unkBC) & ~self->unkBC) >> 31) != 0)
            s->unk4[idx >> 3] |= mask;
        else
            s->unk4[idx >> 3] &= ~mask;
    }
}
}
