// REL unit .text 0xC8558..0xC86A8 (weapons: 3-bit stream writer).
//
// Writes the low three bits of +0x70 into the bit stream at the cursor +0x10
// (LSB-first source bits, LSB-first destination bits), byte by byte, and
// advances the cursor by three. The write is skipped when three bits do not
// fit in the buffer at +8. The byte at +4 is the buffer.
//
// fn_1_C9960 is the same function at another address (identical retail code).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c8558.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct BitStream {
    u32 unk0;      // 0x00
    u8* data;      // 0x04
    u32 size;      // 0x08
    u8 padC[4];    // 0x0C
    u32 pos;       // 0x10
};

struct Obj {
    u8 pad0[0x70];
    u32 unk70;     // 0x70
};

extern "C" {
void fn_1_C2BC0(void* self, void* stream);

void fn_1_C8558(Obj* self, BitStream* s) {
    u32 pos;
    u32 left;
    u32 src;
    u32 value;

    fn_1_C2BC0(self, s);
    pos = s->pos;
    if (pos + 3 > s->size)
        return;
    value = self->unk70;
    left = 3;
    src = 0;
    while (left != 0) {
        u32 srcOff = src & 7;
        u32 dstOff = pos & 7;
        u32 n = 8 - srcOff;
        u32 mask;
        u32 bits;

        if (left < n)
            n = left;
        if (n > 8 - dstOff)
            n = 8 - dstOff;

        mask = ((1u << n) - 1) << dstOff;
        s->data[pos >> 3] &= ~mask;
        bits = (value >> src) & ((1u << n) - 1);
        s->data[pos >> 3] |= bits << dstOff;

        src += n;
        pos += n;
        left -= n;
    }
    s->pos += 3;
}
}
