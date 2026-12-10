// REL unit .text 0xD3644..0xD3704 (weapons: stream readers).
//
// fn_1_D3644 advances the stream cursor at +0xC, reads that bit of the byte
// array at +4 into the byte at +0x90 (0 past the capacity);
// fn_1_D36C4 copies the byte at +0xD0 of the source into +0x90.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3644.s).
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
    unsigned char pad0[0xD0];
    u8 unkD0;         // 0xD0
};

struct Obj {
    unsigned char pad0[0x90];
    u8 unk90;         // 0x90
};

extern "C" {
void fn_1_D1C78(void* self, void* s);
void fn_1_D1530(void* self, void* s);

void fn_1_D3644(Obj* self, Stream* s) {
    u32 idx;
    u32 next;
    u32 v;

    fn_1_D1530(self, s);
    idx = s->unkC;
    next = idx + 1;
    if (next > s->unk10) {
        v = 0;
    } else {
        s->unkC = next;
        v = (s->unk4[idx >> 3] & (1 << (idx & 7))) != 0;
    }
    self->unk90 = v;
}

void fn_1_D36C4(Obj* self, Sub* s) {
    fn_1_D1C78(self, s);
    self->unk90 = s->unkD0;
}
}
