// REL unit .text 0xC93C0..0xC9480 (weapons: bit-stream readers).
//
// fn_1_C93C0 advances the cursor at +0xC of the stream, reads that bit of the
// byte array at +4 into the byte at +0x40 (0 past the capacity);
// fn_1_C9440 copies the byte at +0x70 of the stream into +0x40.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c93c0.s).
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
    unsigned char pad14[0x70 - 0x14];
    u8 unk70;         // 0x70
};

struct Obj {
    unsigned char pad0[0x40];
    u8 unk40;         // 0x40
};

extern "C" {
void fn_1_C2F58(void* self, void* s);
void fn_1_C30B8(void* self, void* s);

void fn_1_C93C0(Obj* self, Stream* s) {
    u32 idx;
    u32 next;
    u32 v;

    fn_1_C2F58(self, s);
    idx = s->unkC;
    next = idx + 1;
    if (next > s->unk10) {
        v = 0;
    } else {
        s->unkC = next;
        v = (s->unk4[idx >> 3] & (1 << (idx & 7))) != 0;
    }
    self->unk40 = v;
}

void fn_1_C9440(Obj* self, Stream* s) {
    fn_1_C30B8(self, s);
    self->unk40 = s->unk70;
}
}
