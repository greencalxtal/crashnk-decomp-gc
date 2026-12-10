// REL unit .text 0xD2DC4..0xD2E84 (weapons: stream readers).
//
// fn_1_D2DC4 copies the byte at +0x90 of the source into +0x90;
// fn_1_D2E04 advances the stream cursor at +0xC, reads that bit of the byte
// array at +4 into the byte at +0x90 (0 past the capacity).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d2dc4.s).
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
    unsigned char pad0[0x90];
    u8 unk90;         // 0x90
};

struct Obj {
    unsigned char pad0[0x90];
    u8 unk90;         // 0x90
};

extern "C" {
void fn_1_D1C78(void* self, void* s);
void fn_1_D1530(void* self, void* s);

void fn_1_D2DC4(Obj* self, Sub* s) {
    fn_1_D1C78(self, s);
    self->unk90 = s->unk90;
}

void fn_1_D2E04(Obj* self, Stream* s) {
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
}
