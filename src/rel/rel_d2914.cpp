// REL unit .text 0xD2914..0xD29B4 (weapons: one-bit state write, carved from
// auto/tu_0d2144; the rest stays in the auto unit).
//
// fn_1_D2914 runs fn_1_D0128(self, stream) and writes one bit of the +0xD4
// byte at the stream position (data +0x4, capacity +0x8, bit index +0x10),
// advancing it when the bit fits.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d2144.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct BitStream {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Self {
    u8 pad0[0xD4];
    u8 bD4;        // 0xD4
};

extern "C" {
void fn_1_D0128(void* self, void* stream);

void fn_1_D2914(Self* self, BitStream* s) {
    fn_1_D0128(self, s);
    u32 pos = s->bit;
    u8 b = self->bD4;
    if (pos + 1 <= s->cap) {
        bool v = b != 0;
        s->bit = pos + 1;
        if (v)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}
}
