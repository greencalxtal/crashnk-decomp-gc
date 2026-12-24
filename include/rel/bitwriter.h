#ifndef REL_BITWRITER_H
#define REL_BITWRITER_H

// Bit stream writer. A field is written only if it fits, LSB first, in
// byte-wide chunks. The field is read as little-endian bytes: CodeWarrior
// (big endian) swaps the word first, a little-endian port reads it as is.

struct BitWriter {
    unsigned int unk0;    // 0x00
    unsigned char* data;  // 0x04
    unsigned int size;    // 0x08, in bits
    unsigned int unkC;    // 0x0C
    unsigned int pos;     // 0x10, in bits
};

static inline unsigned int min_u(unsigned int a, unsigned int b) {
    return a < b ? a : b;
}

static inline void copy_bits(BitWriter* s, unsigned int dst, const unsigned char* from,
                             unsigned int src, unsigned int n) {
    if ((dst & 7) == 0 && (src & 7) == 0 && (n >> 3) != 0) {
        unsigned int count = n >> 3;
        unsigned int si = src >> 3;
        unsigned int di = dst >> 3;
        for (unsigned int i = 0; i < count; i++)
            s->data[di++] = from[si++];
        dst = di << 3;
        src = si << 3;
        n &= 7;
    }
    while (n != 0) {
        unsigned int so = src & 7;
        unsigned int o = dst & 7;
        unsigned int chunk = 8 - so;
        chunk = min_u(min_u(n, chunk), 8 - o);
        s->data[dst >> 3] =
            chunk == 8 ? 0 : s->data[dst >> 3] & ~(((1 << chunk) - 1) << o);
        s->data[dst >> 3] |=
            (chunk == 8 ? from[src >> 3] : (from[src >> 3] >> so) & ((1 << chunk) - 1)) << o;
        src += chunk;
        dst += chunk;
        n -= chunk;
    }
}

static inline void write_bits(BitWriter* s, unsigned int field, unsigned int bits) {
    unsigned int value = field;
    if (s->pos + bits <= s->size) {
#ifdef __MWERKS__
        value = (value >> 24) + ((value >> 8) & 0xFF00) + ((value << 8) & 0xFF0000) +
                (value << 24);
#endif
        copy_bits(s, s->pos, (const unsigned char*)&value, 0, bits);
        s->pos += bits;
    }
}

static inline void write_flag(BitWriter* s, unsigned char set) {
    unsigned int pos = s->pos;
    unsigned int next = pos + 1;
    if (next <= s->size) {
        s->pos = next;
        if (set)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

#endif
