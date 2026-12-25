// REL unit .text 0xC644C..0xC65A4 (weapons: orientation stream read).
//
// fn_1_C644C runs the fn_1_C2F58 base write and reads two bits (LSB first)
// into +0x40. The bit reader is the one matched in rel_50d8.cpp.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Stream {
    u32 pad0;
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 limit;     // 0x10, in bits
};

struct Obj {
    u8 pad0[0x40];
    u32 u40;       // 0x40
};

static inline u32 swap32(u32 v) {
#ifdef PORT
    return v;  // little-endian host: the value is already in stream order
#else
    return (v >> 24) + ((v >> 8) & 0xFF00) + ((v << 8) & 0xFF0000) + (v << 24);
#endif
}

static inline u32 umin(u32 a, u32 b) {
    return a < b ? a : b;
}

// Copies count bits from the stream at bit src into p.
static inline void copyOut(Stream* s, u8* p, u32 src, u32 count) {
    u32 left = count;
    u32 dst = 0;
    if ((src & 7) == 0 && (dst & 7) == 0 && count >= 8) {
        u32 bytes = left >> 3;
        src >>= 3;
        dst >>= 3;
        left = count & 7;
        for (u32 i = 0; i < bytes; i++)
            p[dst++] = s->data[src++];
        src <<= 3;
        dst <<= 3;
    }
    while (left != 0) {
        u32 room = 8 - (dst & 7);
        u32 n = 8 - (src & 7);
        room = umin(left, room);
        n = umin(room, n);
        p[dst >> 3] = n == 8 ? 0 : p[dst >> 3] & ~(((1 << n) - 1) << (dst & 7));
        p[dst >> 3] |= (n == 8 ? s->data[src >> 3]
                               : ((1 << n) - 1) & (s->data[src >> 3] >> (src & 7)))
                       << (dst & 7);
        dst += n;
        src += n;
        left -= n;
    }
}

static inline u32 readBits(Stream* s, u32 count) {
    u32 pos = s->index;
    if (pos + count > s->limit)
        return 0;
    u32 v = 0;
    copyOut(s, (u8*)&v, pos, count);
    s->index += count;
    v = swap32(v);
    return v;
}

extern "C" {
void fn_1_C2F58(void* self, void* stream);

void fn_1_C644C(Obj* self, Stream* s) {
    fn_1_C2F58(self, s);
    self->u40 = readBits(s, 2);
}
}
