// REL unit .text 0xBD5E8..0xBD6E0 (weapons: bit write and release).
//
// fn_1_BD5E8 advances the cursor at +0x10 of the stream and sets or clears
// that bit of the byte array at +4, depending on the 0x80000000 test of the
// word at +0x104; fn_1_BD694 clears +0xF0 when it still points at the released
// argument.
//
// The bit-test expression is written exactly as retail computes it
// ((-x) & ~x) >> 31: the port must keep that predicate.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bd5e8.s).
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
    unsigned char padC[0x10 - 0xC];
    u32 unk10;        // 0x10
};

struct Obj {
    unsigned char pad0[0xF0];
    u32 unkF0;        // 0xF0
    unsigned char padF4[0x104 - 0xF4];
    u32 unk104;       // 0x104
};

extern "C" {
void fn_1_B6BB8(void* self, void* s);
void fn_1_B6164(void* self, void* p);

void fn_1_BD5E8(Obj* self, Stream* s) {
    u32 idx;
    u32 next;
    u32 flag;
    u32 mask;

    fn_1_B6BB8(self, s);
    idx = s->unk10;
    next = idx + 1;
    flag = ((-self->unk104) & ~self->unk104) >> 31;
    if (next > s->unk8)
        return;
    s->unk10 = next;
    mask = 1 << (idx & 7);
    if (flag != 0)
        s->unk4[idx >> 3] |= mask;
    else
        s->unk4[idx >> 3] &= ~mask;
}

void fn_1_BD694(Obj* self, void* p) {
    fn_1_B6164(self, p);
    if (self->unkF0 == (u32)p)
        self->unkF0 = 0;
}
}
