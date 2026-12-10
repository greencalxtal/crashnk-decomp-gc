// REL unit .text 0xBD830..0xBD8C8 (weapons: bit-array index and flag).
//
// fn_1_BD830 advances the cursor at +0x0C, reads that bit of the byte array at
// +4 and stores it at self+0x70 (0 when the cursor is past the capacity);
// fn_1_BD8B0 stores whether the word at +0x104 is nonzero.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bd830.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    unsigned char pad0[0x70];
    u8 unk70;         // 0x70
};

struct Sub {
    u32 unk0;         // 0x00
    u8* unk4;         // 0x04
    u32 unk8;         // 0x08
    u32 unkC;         // 0x0C
    u32 unk10;        // 0x10
    unsigned char pad14[0x104 - 0x14];
    u32 unk104;       // 0x104
};

extern "C" {
void fn_1_B71A8(void* a, void* b);

void fn_1_BD830(Obj* self, Sub* s) {
    u32 idx;
    u32 next;
    u8 value;

    fn_1_B71A8(self, s);
    idx = s->unkC;
    next = idx + 1;
    if (next > s->unk10) {
        value = 0;
    } else {
        s->unkC = next;
        value = (s->unk4[idx >> 3] & (1 << (idx & 7))) != 0;
    }
    self->unk70 = value;
}

void fn_1_BD8B0(Obj* self, Sub* s) {
    u32 x = s->unk104;
    self->unk70 = (x & -x) >> 31;
}
}
