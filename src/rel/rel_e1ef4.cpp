// REL unit .text 0xE1EF4..0xE24D8 (weapons: item event bit-stream reader).
//
// fn_1_E1EF4 reads four fields from the stream: 4 bits (id-1), 4 bits, 32 bits
// and a flag bit followed by an optional 32 bits (-1 when clear). It then
// takes the counter value at lbl_1_bss_84C0->+4->+0xC, subtracts the 32-bit
// field, adds fn_1_25B00() after fn_1_258D0(counter), and dispatches through
// lbl_1_bss_2B3D4: fn_1_AAED4(manager, value) when the id was 0, else
// fn_1_AABDC(manager, id, field2, value, optional).
//
// The bit reader is the inlined stream helper retail repeats per read: bits
// are taken LSB-first from stream->data at stream->bit (a bit index, capacity
// at +0x10), packed into a word buffer and returned byte-swapped.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1ef4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Stream {
    u8 pad0[4];
    u8* data;      // 0x04
    u8 pad8[4];
    u32 bit;       // 0x0C
    u32 cap;       // 0x10
};

struct Sub {
    u8 pad0[0xC];
    u32 f0C;       // 0x0C
};

struct Counter {
    u8 pad0[4];
    Sub* sub;      // 0x04
};

extern "C" {
extern Counter* lbl_1_bss_84C0;
extern void* lbl_1_bss_2B3D4;

void fn_1_258D0(void* o);
u32 fn_1_25B00();
void fn_1_AAED4(void* a, s32 b);
void fn_1_AABDC(void* a, s32 b, s32 c, s32 d, s32 e);

static inline u32 readBits(Stream* s, u32 n) {
    if (s->bit + n > s->cap)
        return 0;
    u8 tmp[4];
    tmp[0] = 0;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    u32 dst = 0;
    u32 src = s->bit;
    u32 left = n;
    while (left != 0) {
        u32 db = dst & 7;
        u32 sb = src & 7;
        u32 chunk = 8 - db;
        if (left < chunk)
            chunk = left;
        if (chunk > 8 - sb)
            chunk = 8 - sb;
        u32 bits;
        if (chunk == 8) {
            tmp[dst >> 3] = 0;
            bits = s->data[src >> 3];
        } else {
            tmp[dst >> 3] &= ~(((1u << chunk) - 1) << db);
            bits = (s->data[src >> 3] >> sb) & ((1u << chunk) - 1);
        }
        tmp[dst >> 3] |= bits << db;
        dst += chunk;
        src += chunk;
        left -= chunk;
    }
    s->bit += n;
    return tmp[0] | (tmp[1] << 8) | (tmp[2] << 16) | (tmp[3] << 24);
}

void fn_1_E1EF4(void* self, Stream* s) {
    s32 id = (s32)readBits(s, 4) - 1;
    s32 field2 = (s32)readBits(s, 4);
    s32 field3 = (s32)readBits(s, 32);
    s32 optional;
    if (readBits(s, 1) != 0)
        optional = (s32)readBits(s, 32);
    else
        optional = -1;
    s32 value = (s32)(((Sub*)((Counter*)lbl_1_bss_84C0)->sub)->f0C - (u32)field3);
    fn_1_258D0(lbl_1_bss_84C0);
    value += (s32)fn_1_25B00();
    if (id != -1)
        fn_1_AABDC(lbl_1_bss_2B3D4, id, field2, value, optional);
    else
        fn_1_AAED4(lbl_1_bss_2B3D4, value);
}
}
