// CRI MPS/GC MPEG-1 style block decoder (.text 0x801BD824..0x801C1CBC), the
// first of the three AC-coefficient decoders in the CRI block (siblings
// fn_801C1CBC/fn_801C5EEC, docs/CENSUS.md). Flags: cflags_engine in
// configure.py (GC/2.7).
//
// fn_801BD824(bits, dec) decodes the run/level codes of one 8x8 block from a
// bit reader and writes dequantised, scaled coefficients as floats into
// dec->out[0..63] (zeroed first):
//   BitCtx (r3): +0x00 current word (already shifted left by the consumed
//     bits), +0x04 next word, +0x08 consumed bit count (0..31), +0x0C pointer
//     to the next stream word, +0x10 32-bit VLC table (long codes: low byte
//     run (0x40 = escape), byte 1 level, high half code length), +0x14,
//     +0x18, +0x1C, +0x20, +0x24, +0x28 s16 tables for the 11, 13, 14, 15,
//     16 and 17 bit codes, +0x2C signed zig-zag position table, +0x34 float
//     scale table.
//   DecCtx (r4): +0x00 run, +0x04 level, +0x08 sign, +0x0C code length,
//     +0x10 first position, +0x14 last position, +0x1C float output, +0x20
//     quantiser matrix (u8), +0x24 quantiser scale.
// The first code is decoded without the dispatch table; afterwards the next
// stream byte indexes a 256-entry table (retail: a jump table, 0x8022D898,
// to 86 hand-unrolled handlers). The retail handlers are the fast paths for
// the common one/two-coefficient codes (1 or 2 coefficients with level
// 1..4, 0x80..0xBF is the 2-bit end code); the long codes (0x00..0x07,
// 0x20..0x27) use the generic decoder, the same code as the first symbol.
// kFast below was generated from the 86 retail handlers (bits, zig-zag
// offsets, multiplier 2*level+1, sign, whether the handler loops or exits).
// Dequantisation: v = ((2*level+1) * qscale * qmat[pos]) >> 4; v = (v-1)|1;
// negated if the sign bit is set; out[pos] = (float)v * scale[pos].
// Return value: the last position, negated if it differs from the first.
// Stream words are big-endian; they are read bytewise so the code does not
// depend on the host byte order.

typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;

struct BitCtx {
    u32 w0;
    u32 w1;
    int pos;
    const u8* next;
    const u32* longTab;
    const s16* t11;
    const s16* t13;
    const s16* t14;
    const s16* t15;
    const s16* t16;
    const s16* t17;
    const s8* zigzag;
    int pad30;
    const float* scale;
};

struct DecCtx {
    int run;
    int level;
    int sign;
    int nbits;
    int first;
    int last;
    int pad18;
    float* out;
    const u8* qmat;
    int qscale;
};

struct FastEntry {
    s8 kind;  // 0: end code, 1/2: one/two coefficients, -1: generic code, -2: escape
    u8 bits;  // total code length
    u8 stop;  // 1: leave the loop after this code
    u8 off1, mul1, neg1;
    u8 off2, mul2, neg2;
};

static const FastEntry kFast[256] = {
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 00
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 02
    {-2,0,0,0,0,0,0,0,0}, {-2,0,0,0,0,0,0,0,0},  // 04
    {-2,0,0,0,0,0,0,0,0}, {-2,0,0,0,0,0,0,0,0},  // 06
    {1,8,0,3,5,0,0,0,0}, {1,8,0,3,5,1,0,0,0},  // 08
    {1,8,0,10,3,0,0,0,0}, {1,8,0,10,3,1,0,0,0},  // 0A
    {1,8,0,1,9,0,0,0,0}, {1,8,0,1,9,1,0,0,0},  // 0C
    {1,8,0,9,3,0,0,0,0}, {1,8,0,9,3,1,0,0,0},  // 0E
    {1,7,0,8,3,0,0,0,0}, {1,7,0,8,3,0,0,0,0},  // 10
    {1,7,0,8,3,1,0,0,0}, {1,7,0,8,3,1,0,0,0},  // 12
    {1,7,0,7,3,0,0,0,0}, {1,7,0,7,3,0,0,0,0},  // 14
    {1,7,0,7,3,1,0,0,0}, {1,7,0,7,3,1,0,0,0},  // 16
    {1,7,0,2,5,0,0,0,0}, {1,7,0,2,5,0,0,0,0},  // 18
    {1,7,0,2,5,1,0,0,0}, {1,7,0,2,5,1,0,0,0},  // 1A
    {1,7,0,6,3,0,0,0,0}, {1,7,0,6,3,0,0,0,0},  // 1C
    {1,7,0,6,3,1,0,0,0}, {1,7,0,6,3,1,0,0,0},  // 1E
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 20
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 22
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 24
    {-1,0,0,0,0,0,0,0,0}, {-1,0,0,0,0,0,0,0,0},  // 26
    {1,6,0,1,7,0,0,0,0}, {1,6,0,1,7,0,0,0,0},  // 28
    {1,8,1,1,7,0,0,0,0}, {1,6,0,1,7,0,0,0,0},  // 2A
    {1,6,0,1,7,1,0,0,0}, {1,6,0,1,7,1,0,0,0},  // 2C
    {1,8,1,1,7,1,0,0,0}, {1,6,0,1,7,1,0,0,0},  // 2E
    {1,6,0,5,3,0,0,0,0}, {1,6,0,5,3,0,0,0,0},  // 30
    {1,8,1,5,3,0,0,0,0}, {1,6,0,5,3,0,0,0,0},  // 32
    {1,6,0,5,3,1,0,0,0}, {1,6,0,5,3,1,0,0,0},  // 34
    {1,8,1,5,3,1,0,0,0}, {1,6,0,5,3,1,0,0,0},  // 36
    {1,6,0,4,3,0,0,0,0}, {1,6,0,4,3,0,0,0,0},  // 38
    {1,8,1,4,3,0,0,0,0}, {1,6,0,4,3,0,0,0,0},  // 3A
    {1,6,0,4,3,1,0,0,0}, {1,6,0,4,3,1,0,0,0},  // 3C
    {1,8,1,4,3,1,0,0,0}, {1,6,0,4,3,1,0,0,0},  // 3E
    {1,5,0,1,5,0,0,0,0}, {1,5,0,1,5,0,0,0,0},  // 40
    {1,5,0,1,5,0,0,0,0}, {1,5,0,1,5,0,0,0,0},  // 42
    {1,7,1,1,5,0,0,0,0}, {1,7,1,1,5,0,0,0,0},  // 44
    {2,8,0,1,5,0,2,3,0}, {2,8,0,1,5,0,2,3,1},  // 46
    {1,5,0,1,5,1,0,0,0}, {1,5,0,1,5,1,0,0,0},  // 48
    {1,5,0,1,5,1,0,0,0}, {1,5,0,1,5,1,0,0,0},  // 4A
    {1,7,1,1,5,1,0,0,0}, {1,7,1,1,5,1,0,0,0},  // 4C
    {2,8,0,1,5,1,2,3,0}, {2,8,0,1,5,1,2,3,1},  // 4E
    {1,5,0,3,3,0,0,0,0}, {1,5,0,3,3,0,0,0,0},  // 50
    {1,5,0,3,3,0,0,0,0}, {1,5,0,3,3,0,0,0,0},  // 52
    {1,7,1,3,3,0,0,0,0}, {1,7,1,3,3,0,0,0,0},  // 54
    {2,8,0,3,3,0,4,3,0}, {2,8,0,3,3,0,4,3,1},  // 56
    {1,5,0,3,3,1,0,0,0}, {1,5,0,3,3,1,0,0,0},  // 58
    {1,5,0,3,3,1,0,0,0}, {1,5,0,3,3,1,0,0,0},  // 5A
    {1,7,1,3,3,1,0,0,0}, {1,7,1,3,3,1,0,0,0},  // 5C
    {2,8,0,3,3,1,4,3,0}, {2,8,0,3,3,1,4,3,1},  // 5E
    {1,4,0,2,3,0,0,0,0}, {1,4,0,2,3,0,0,0,0},  // 60
    {1,4,0,2,3,0,0,0,0}, {1,4,0,2,3,0,0,0,0},  // 62
    {1,4,0,2,3,0,0,0,0}, {1,4,0,2,3,0,0,0,0},  // 64
    {2,8,0,2,3,0,4,3,0}, {2,8,0,2,3,0,4,3,1},  // 66
    {1,6,1,2,3,0,0,0,0}, {1,6,1,2,3,0,0,0,0},  // 68
    {1,6,1,2,3,0,0,0,0}, {1,6,1,2,3,0,0,0,0},  // 6A
    {2,7,0,2,3,0,3,3,0}, {2,7,0,2,3,0,3,3,0},  // 6C
    {2,7,0,2,3,0,3,3,1}, {2,7,0,2,3,0,3,3,1},  // 6E
    {1,4,0,2,3,1,0,0,0}, {1,4,0,2,3,1,0,0,0},  // 70
    {1,4,0,2,3,1,0,0,0}, {1,4,0,2,3,1,0,0,0},  // 72
    {1,4,0,2,3,1,0,0,0}, {1,4,0,2,3,1,0,0,0},  // 74
    {2,8,0,2,3,1,4,3,0}, {2,8,0,2,3,1,4,3,1},  // 76
    {1,6,1,2,3,1,0,0,0}, {1,6,1,2,3,1,0,0,0},  // 78
    {1,6,1,2,3,1,0,0,0}, {1,6,1,2,3,1,0,0,0},  // 7A
    {2,7,0,2,3,1,3,3,0}, {2,7,0,2,3,1,3,3,0},  // 7C
    {2,7,0,2,3,1,3,3,1}, {2,7,0,2,3,1,3,3,1},  // 7E
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 80
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 82
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 84
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 86
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 88
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 8A
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 8C
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 8E
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 90
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 92
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 94
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 96
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 98
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 9A
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 9C
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // 9E
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // A0
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // A2
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // A4
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // A6
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // A8
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // AA
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // AC
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // AE
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // B0
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // B2
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // B4
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // B6
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // B8
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // BA
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // BC
    {0,2,1,0,0,0,0,0,0}, {0,2,1,0,0,0,0,0,0},  // BE
    {1,3,0,1,3,0,0,0,0}, {1,3,0,1,3,0,0,0,0},  // C0
    {1,3,0,1,3,0,0,0,0}, {1,3,0,1,3,0,0,0,0},  // C2
    {1,3,0,1,3,0,0,0,0}, {1,3,0,1,3,0,0,0,0},  // C4
    {1,3,0,1,3,0,0,0,0}, {1,3,0,1,3,0,0,0,0},  // C6
    {2,8,0,1,3,0,2,5,0}, {2,8,0,1,3,0,2,5,1},  // C8
    {2,8,0,1,3,0,4,3,0}, {2,8,0,1,3,0,4,3,1},  // CA
    {2,7,0,1,3,0,3,3,0}, {2,7,0,1,3,0,3,3,0},  // CC
    {2,7,0,1,3,0,3,3,1}, {2,7,0,1,3,0,3,3,1},  // CE
    {1,5,1,1,3,0,0,0,0}, {1,5,1,1,3,0,0,0,0},  // D0
    {1,5,1,1,3,0,0,0,0}, {1,5,1,1,3,0,0,0,0},  // D2
    {1,5,1,1,3,0,0,0,0}, {1,5,1,1,3,0,0,0,0},  // D4
    {1,5,1,1,3,0,0,0,0}, {1,5,1,1,3,0,0,0,0},  // D6
    {2,6,0,1,3,0,2,3,0}, {2,6,0,1,3,0,2,3,0},  // D8
    {2,8,1,1,3,0,2,3,0}, {2,6,0,1,3,0,2,3,0},  // DA
    {2,6,0,1,3,0,2,3,1}, {2,6,0,1,3,0,2,3,1},  // DC
    {2,8,1,1,3,0,2,3,1}, {2,6,0,1,3,0,2,3,1},  // DE
    {1,3,0,1,3,1,0,0,0}, {1,3,0,1,3,1,0,0,0},  // E0
    {1,3,0,1,3,1,0,0,0}, {1,3,0,1,3,1,0,0,0},  // E2
    {1,3,0,1,3,1,0,0,0}, {1,3,0,1,3,1,0,0,0},  // E4
    {1,3,0,1,3,1,0,0,0}, {1,3,0,1,3,1,0,0,0},  // E6
    {2,8,0,1,3,1,2,5,0}, {2,8,0,1,3,1,2,5,1},  // E8
    {2,8,0,1,3,1,4,3,0}, {2,8,0,1,3,1,4,3,1},  // EA
    {2,7,0,1,3,1,3,3,0}, {2,7,0,1,3,1,3,3,0},  // EC
    {2,7,0,1,3,1,3,3,1}, {2,7,0,1,3,1,3,3,1},  // EE
    {1,5,1,1,3,1,0,0,0}, {1,5,1,1,3,1,0,0,0},  // F0
    {1,5,1,1,3,1,0,0,0}, {1,5,1,1,3,1,0,0,0},  // F2
    {1,5,1,1,3,1,0,0,0}, {1,5,1,1,3,1,0,0,0},  // F4
    {1,5,1,1,3,1,0,0,0}, {1,5,1,1,3,1,0,0,0},  // F6
    {2,6,0,1,3,1,2,3,0}, {2,6,0,1,3,1,2,3,0},  // F8
    {2,8,1,1,3,1,2,3,0}, {2,6,0,1,3,1,2,3,0},  // FA
    {2,6,0,1,3,1,2,3,1}, {2,6,0,1,3,1,2,3,1},  // FC
    {2,8,1,1,3,1,2,3,1}, {2,6,0,1,3,1,2,3,1},  // FE
};

static inline u32 loadBE(const u8* p) {
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | (u32)p[3];
}

// Consume n bits: retail keeps w0 pre-shifted and refills when the counter
// reaches 32.
static inline void skipBits(BitCtx* b, int n) {
    int p = b->pos + n;
    if (p >= 32) {
        p -= 32;
        b->w0 = b->w1 << p;
        b->w1 = loadBE(b->next);
        b->next += 4;
    } else {
        b->w0 <<= n;
    }
    b->pos = p;
}

static inline u32 peekBits(const BitCtx* b) {
    return b->pos ? (b->w0 | (b->w1 >> (32 - b->pos))) : b->w0;
}

static inline int shortAt(const s16* t, int byteOff) {
    return *(const s16*)((const u8*)t + byteOff);
}

static inline void setFromShort(DecCtx* d, int v, int nbits, int sign) {
    d->nbits = nbits;
    d->run = v & 0xFF;
    d->level = (s8)((u32)v >> 8);
    d->sign = sign;
}

// Escape code (000001): 6-bit run, 8-bit level (16-bit if the 8-bit level has
// its low seven bits clear). x is the peek word shifted left by one.
static inline void decodeEscape(DecCtx* d, u32 x) {
    int v = (int)((x >> 11) & 0xFFFF) >> 2;
    int level = (s8)v;
    int nbits = 0x14;
    d->run = (s8)((u32)v >> 8);
    d->nbits = nbits;
    if ((level & 0x7F) == 0) {
        d->nbits = nbits + 8;
        level = (level << 1) | (int)((x >> 5) & 0xFF);
    }
    if (level < 0) {
        level = -level;
        d->sign = 1;
    } else {
        d->sign = 0;
    }
    d->level = level;
}

// Generic code decode on x = peek << 1 (the leading-1 code is handled by the
// first symbol only). Fills run/level/sign/nbits.
static void decodeCode(const BitCtx* b, DecCtx* d, u32 x) {
    u32 top = x >> 24;
    if (top == 1) {
        u32 s = x >> 19;
        setFromShort(d, shortAt(b->t14, (int)(s & ~1u)), 0xE, (int)(s & 1));
    } else if (top == 0) {
        if ((int)(x << 8) < 0) {
            u32 s = (x >> 18) & 0x1F;
            setFromShort(d, shortAt(b->t15, (int)(s & ~1u)), 0xF, (int)(s & 1));
        } else if ((int)(x << 9) < 0) {
            u32 s = (x >> 17) & 0x1F;
            setFromShort(d, shortAt(b->t16, (int)(s & ~1u)), 0x10, (int)(s & 1));
        } else {
            u32 s = (x >> 16) & 0x1F;
            setFromShort(d, shortAt(b->t17, (int)(s & ~1u)), 0x11, (int)(s & 1));
        }
    } else if (top >= 8) {
        u32 w = *(const u32*)((const u8*)b->longTab + ((top << 1) & ~3u));
        d->run = (int)(w & 0xFF);
        if (d->run == 0x40) {
            decodeEscape(d, x);
        } else {
            int n = (int)(w >> 16);
            d->nbits = n;
            d->level = (s8)(w >> 8);
            d->sign = (33 - n >= 32) ? 0 : (int)((x >> (33 - n)) & 1);
        }
    } else if (top >= 4) {
        u32 s = x >> 22;
        setFromShort(d, shortAt(b->t11, (int)(s & ~1u)), 0xB, (int)(s & 1));
    } else {
        u32 s = x >> 20;
        setFromShort(d, shortAt(b->t13, (int)(s & ~1u)), 0xD, (int)(s & 1));
    }
}

static inline void putCoef(const BitCtx* b, DecCtx* d, int pos, int mul, int neg) {
    int v = (mul * d->qscale * d->qmat[pos]) >> 4;
    v = (v - 1) | 1;
    if (neg) v = -v;
    d->last = pos;
    d->out[pos] = (float)v * b->scale[pos];
}

extern "C" int fn_801BD824(BitCtx* b, DecCtx* d) {
    int i;
    for (i = 0; i < 64; i++) d->out[i] = 0.0f;

    // First code (retail also tests for the 2-bit "1s" code).
    u32 p = peekBits(b);
    if ((int)p < 0) {
        d->run = 0;
        d->level = 1;
        d->sign = (int)((p >> 30) & 1);
        d->nbits = 2;
    } else {
        decodeCode(b, d, p << 1);
    }
    skipBits(b, d->nbits);

    const s8* zz = b->zigzag + d->run;
    int pos = zz[0];
    d->first = pos;
    d->last = pos;
    {
        int v = (((d->level * 2 + 1) * d->qscale) * d->qmat[pos]) >> 4;
        v = (v - 1) | 1;
        if (d->sign) v = -v;
        d->out[pos] = (float)v * b->scale[pos];
    }

    for (;;) {
        p = peekBits(b);
        const FastEntry& e = kFast[p >> 24];
        if (e.kind > 0) {
            skipBits(b, e.bits);
            putCoef(b, d, zz[e.off1], e.mul1, e.neg1);
            if (e.kind == 2) {
                zz += e.off2;
                putCoef(b, d, zz[0], e.mul2, e.neg2);
            } else if (!e.stop) {
                zz += e.off1;
            }
            if (e.stop) break;
        } else if (e.kind == 0) {
            skipBits(b, e.bits);
            break;
        } else {
            if (e.kind == -2) decodeEscape(d, p << 1);
            else decodeCode(b, d, p << 1);
            skipBits(b, d->nbits);
            zz += d->run + 1;
            pos = zz[0];
            d->last = pos;
            {
                int v = (((d->level * 2 + 1) * d->qscale) * d->qmat[pos]) >> 4;
                v = (v - 1) | 1;
                if (d->sign) v = -v;
                d->out[pos] = (float)v * b->scale[pos];
            }
        }
    }

    int r = d->last;
    if (r != d->first) r = -r;
    d->last = r;
    return d->last;
}
