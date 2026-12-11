// REL unit .text 0xBB5F4..0xBB8A4 (weapons: state deserialisation).
//
// fn_1_BB5F4 runs the fn_1_B71A8 base read, reads a 16-bit big-endian field
// from the bit stream (MSB first), negates it when the next bit is set and
// stores it at +0x70, then stores two single bits at +0x72/+0x73.
// fn_1_BB878 copies the +0xA halfword of the object at +0x40, the +0xB8 byte
// and the positive test of +0xBC into the same three fields.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bb5f4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed short s16;

struct Stream {
    u32 pad0;
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 count;     // 0x10
};

struct Sub {
    u8 pad0[0xA];
    u16 unkA;      // 0x0A
};

struct In {
    u8 pad0[0x40];
    Sub* p40;      // 0x40
    u8 pad44[0xB8 - 0x44];
    u8 bB8;        // 0xB8
    u8 padB9[0xBC - 0xB9];
    u32 uBC;       // 0xBC
};

struct Out {
    u8 pad0[0x70];
    s16 s70;       // 0x70
    u8 b72;        // 0x72
    u8 b73;        // 0x73
};

extern "C" {
void fn_1_B71A8(void* self, void* s);

static inline u8 readBit(Stream* s) {
    u32 bit = s->index;
    if (bit + 1 > s->count)
        return 0;
    s->index = bit + 1;
    return ((1 << (bit & 7)) & s->data[bit >> 3]) != 0;
}

static inline u32 readBits(Stream* s, u32 n) {
    u32 pos = s->index;
    if (pos + n > s->count)
        return 0;
    u32 v = 0;
    for (u32 i = 0; i < n; i++)
        v |= (u32)((s->data[(pos + i) >> 3] >> ((pos + i) & 7)) & 1) << i;
    s->index = pos + n;
    return v;
}

static inline u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) |
           (v << 24);
}

void fn_1_BB5F4(Out* self, Stream* s) {
    fn_1_B71A8(self, s);
    s16 v = (s16)bswap32(readBits(s, 0x10));
    if (readBit(s))
        v = -v;
    self->s70 = v;
    self->b72 = readBit(s);
    self->b73 = readBit(s);
}

void fn_1_BB878(Out* self, In* in) {
    self->s70 = (s16)in->p40->unkA;
    self->b72 = in->bB8;
    self->b73 = (((-in->uBC) & ~in->uBC) >> 31) != 0;
}
}
