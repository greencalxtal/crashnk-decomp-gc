// REL unit .text 0x1749C4..0x174FC0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Writes one entity update to a bit stream: message 4, a 16-bit length that is
// filled in afterwards, type, id, the entity's own payload (fn_1_169E50), then
// padding to a byte boundary.
// Names are local placeholders: only offsets, call targets and the field layout
// are verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// Converts a value to the little-endian order of the bit stream.
static inline void toLittle(u32& v) {
#ifndef PORT
    u32 x = v;
    v = (x >> 24) + ((x >> 8) & 0xFF00) + ((x << 8) & 0xFF0000) + (x << 24);
#endif
}

static inline u32 min(u32 a, u32 b) { return a < b ? a : b; }

struct BitStream {
    u8 pad00[4];
    u8* data;   // 0x04
    u32 cap;    // 0x08, in bits
    u32 start;  // 0x0C, in bits
    u32 pos;    // 0x10, in bits

    u32 length() const { return pos - start; }

    void copyBits(u32 dstPos, const u8* src, u32 srcPos, u32 left) {
        u32 n = left;
        if ((dstPos & 7) == 0 && (srcPos & 7) == 0) {
            srcPos >>= 3;
            dstPos >>= 3;
            for (u32 i = 0; i < n >> 3; i++) {
                data[dstPos++] = src[srcPos++];
            }
            dstPos <<= 3;
            srcPos <<= 3;
            left = n & 7;
        }
        while (left != 0) {
            u32 so = srcPos & 7;
            u32 d = dstPos & 7;
            u32 srcLeft = 8 - so;
            u32 dstLeft = 8 - d;
            u32 cnt = min(min(left, srcLeft), dstLeft);
            data[dstPos >> 3] = cnt == 8 ? 0 : data[dstPos >> 3] & ~(((1 << cnt) - 1) << d);
            data[dstPos >> 3] |=
                (cnt == 8 ? src[srcPos >> 3] : ((1 << cnt) - 1) & (src[srcPos >> 3] >> so)) << d;
            srcPos += cnt;
            dstPos += cnt;
            left -= cnt;
        }
    }

    void write(u32 value, u32 n) {
        int v = value;
        if (pos + n <= cap) {
            toLittle(*(u32*)&v);
            copyBits(pos, (const u8*)&v, 0, n);
            pos += n;
        }
    }

    void skip(u32 n) {
        if (pos + n <= cap) {
            pos += n;
        }
    }

    void align() {
        if (pos & 7) {
            skip(8 - (pos & 7));
        }
    }
};

struct Entity {
    u8 pad00[8];
    u8 type;  // 0x08
    u8 pad09;
    u16 id;   // 0x0A
};

struct Server;

extern "C" void fn_1_169E50(Entity* e, BitStream* s, u32 now);

extern "C" void fn_1_1749C4(Server* self, Entity* e, BitStream* s, u32 now) {
    s->write(4, 8);
    u32 mark = s->pos;
    s->skip(16);
    s->write(e->type, 8);
    s->write(e->id, 16);
    u32 before = s->length();
    fn_1_169E50(e, s, now);
    u32 len = s->length() - before;
    u32 end = s->pos;
    s->pos = mark;
    s->write(len, 16);
    s->pos = end;
    s->align();
}
