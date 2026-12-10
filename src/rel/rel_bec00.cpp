// REL unit .text 0xBEC00..0xBED10 (weapons: bit readers).
//
// fn_1_BEC00 reads two bits from the stream into +0x70/+0x71;
// fn_1_BECC8 copies the two bytes at +0xB4/+0xB5 of the source instead.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bec00.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Stream {
    u32 unk0;         // 0x00
    u8* unk4;         // 0x04
    u32 unk8;         // 0x08
    u32 unkC;         // 0x0C
    u32 unk10;        // 0x10
};

struct Sub {
    unsigned char pad0[0xB4];
    u8 unkB4;         // 0xB4
    u8 unkB5;         // 0xB5
};

struct Obj {
    unsigned char pad0[0x70];
    u8 unk70;         // 0x70
    u8 unk71;         // 0x71
};

static inline u32 read_bit(Stream* s) {
    u32 idx = s->unkC;
    u32 next = idx + 1;

    if (next > s->unk10)
        return 0;
    s->unkC = next;
    return (s->unk4[idx >> 3] & (1 << (idx & 7))) != 0;
}

extern "C" {
void fn_1_B71A8(void* self, void* s);
void fn_1_B734C(void* self, void* s);

void fn_1_BEC00(Obj* self, Stream* s) {
    fn_1_B71A8(self, s);
    self->unk70 = read_bit(s);
    self->unk71 = read_bit(s);
}

void fn_1_BECC8(Obj* self, Sub* s) {
    fn_1_B734C(self, s);
    self->unk70 = s->unkB4;
    self->unk71 = s->unkB5;
}
}
