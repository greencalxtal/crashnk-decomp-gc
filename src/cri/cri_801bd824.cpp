// CRI codec block: a bitstream/sample decoder (CENSUS: fn_801BD824 stores
// 32 doubles into a structure, then decodes a bitstream). One large retail
// function (0x4498 bytes): zero the 32-double output, decode one symbol
// with the generic table decode, emit one sample, then loop on the top
// byte of the bit peek. Each peek byte selects, through the retail jump
// table at 0x8022D898, one of: emitting one or two samples with constant
// multiplier/sign (and either looping or finishing), re-running the
// table decode and emitting one variable sample, the 0x40-only variant
// of the big-table decode used for peek bytes 4..7, or (peek bytes
// 128..191) consuming two bits and finishing with no sample. The
// per-byte table below lists, for every peek byte, the bits consumed,
// the entry-table offsets read for the samples and the entry pointer
// advance the retail lbzu forms apply, the constant multipliers and
// signs: it is the retail jump table's blocks transcribed as data.
//
// Stream struct (r3): +0x00 high bit word, +0x04 low bit word,
// +0x08 bits consumed, +0x0c next stream word pointer, +0x10 big int
// table, +0x14/+0x18/+0x1c/+0x20/+0x24/+0x28 short tables, +0x2c entry
// byte table, +0x34 float scale table.
// State struct (r4): +0x00 decoded code index, +0x04 magnitude,
// +0x08 sign, +0x0c bits for the last decode, +0x10 first sample index,
// +0x14 last sample index, +0x1c float output (zeroed as 32 doubles),
// +0x20 unsigned-byte quantizer table, +0x24 coefficient scale.
//
// A sample is: q = qtable[idx] (unsigned byte); v = (q * coef) >> 4
// (arithmetic); t = sign ? -((v-1)|1) : ((v-1)|1) (the retail
// int-to-double magic sequence computes exactly (double)t, as below);
// out[idx] = (float)t * scaleTable[idx]. All field access is through
// fixed offsets, as in cri_801bce54.cpp, because the struct layouts
// are not recovered. Retail symbol names are kept.

static int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static void* ptrAt(const void* base, int off) {
    return *(void* const*)((const char*)base + off);
}
static int scharVal(unsigned char c) {
    return c < 128 ? (int)c : (int)c - 256;
}
// PowerPC slw/srw take six bits of the shift amount; 32..63 give zero.
static unsigned int slw32(unsigned int v, unsigned int n) {
    return (n & 32) ? 0 : v << (n & 31);
}
static unsigned int srw32(unsigned int v, unsigned int n) {
    return (n & 32) ? 0 : v >> (n & 31);
}
// PowerPC extrwi: extract n bits starting at bit b (0 = MSB) into the
// low bits of the result.
static unsigned int extrwi32(unsigned int v, int n, int b) {
    return (v >> (32 - b - n)) & ((1u << n) - 1u);
}

struct CriBits {
    unsigned int hi;
    unsigned int lo;
    int pos;
    unsigned int* next;
    unsigned char* entry;
};

static unsigned int peekBits(const CriBits* bits) {
    unsigned int peek = bits->hi;
    if (bits->pos != 0) {
        peek |= srw32(bits->lo, (unsigned int)(32 - bits->pos));
    }
    return peek;
}
static void refillBits(CriBits* bits, int added) {
    if (bits->pos < 32) {
        bits->hi = slw32(bits->hi, (unsigned int)added);
    } else {
        bits->pos -= 32;
        bits->hi = slw32(bits->lo, (unsigned int)bits->pos);
        bits->lo = *bits->next;
        bits->next++;
    }
}
static void advanceBits(CriBits* bits, int added) {
    bits->pos += added;
    refillBits(bits, added);
}

// Short-table decode tail common to the 11/13/14/15/16/17-bit paths:
// the short's low byte is the code index, its high byte (signed) the
// magnitude, and the low bit of the shifted peek word the sign.
static void decodeShortTail(void* stream, void* state, int tableOff, int bitsConsumed,
                            unsigned int shifted) {
    unsigned int byteOff = shifted & ~1u;
    short value = *(const short*)((const char*)ptrAt(stream, tableOff) + byteOff);
    setWord(state, 0xc, bitsConsumed);
    setWord(state, 0x0, (int)((unsigned int)value & 0xffu));
    setWord(state, 0x4, scharVal((unsigned char)(((unsigned int)value >> 8) & 0xffu)));
    setWord(state, 0x8, (int)(shifted & 1u));
}

// The 0x40-entry path of the big int table: 20 bits normally, 28 when
// the extracted magnitude's low seven bits are zero (the next eight
// bits then extend it), sign from the magnitude's sign.
static void decodeBig40(void* state, unsigned int w) {
    unsigned int f = extrwi32(w, 16, 5);
    int a = (int)f >> 2;
    setWord(state, 0xc, 20);
    setWord(state, 0x0, scharVal((unsigned char)(((unsigned int)a >> 8) & 0xffu)));
    int b = scharVal((unsigned char)((unsigned int)a & 0xffu));
    if ((b & 0x7f) == 0) {
        setWord(state, 0xc, 28);
        b = (b << 1) | (int)extrwi32(w, 8, 19);
    }
    if (b < 0) {
        setWord(state, 0x8, 1);
        b = -b;
    } else {
        setWord(state, 0x8, 0);
    }
    setWord(state, 0x4, b);
}

static void decodeBig(void* stream, void* state, unsigned int w, unsigned int top) {
    // Retail index: extlwi(top, 30, 1), i.e. (top >> 1) << 2 bytes.
    unsigned int byteOff = (top >> 1) << 2;
    unsigned int entryWord =
        (unsigned int)*(const int*)((const char*)ptrAt(stream, 0x10) + byteOff);
    if ((entryWord & 0xffu) != 0x40u) {
        int bitsConsumed = (int)(entryWord >> 16);
        setWord(state, 0x0, (int)(entryWord & 0xffu));
        setWord(state, 0xc, bitsConsumed);
        setWord(state, 0x4, scharVal((unsigned char)((entryWord >> 8) & 0xffu)));
        setWord(state, 0x8, (int)(srw32(w, (unsigned int)(0x21 - bitsConsumed)) & 1u));
        return;
    }
    decodeBig40(state, w);
}

// The generic first-symbol decode, also used for the peek bytes whose
// blocks re-run it (0..3 via the short paths, 32..39 via the big table;
// the compiler specialised the index/sign extraction per range, which
// is the same arithmetic on those ranges).
static void decodeSymbol(void* stream, void* state, unsigned int peek) {
    if ((int)peek < 0) {
        setWord(state, 0x0, 0);
        setWord(state, 0x4, 1);
        setWord(state, 0x8, (int)extrwi32(peek, 1, 1));
        setWord(state, 0xc, 2);
        return;
    }
    unsigned int w = peek << 1;
    unsigned int top = w >> 24;
    if (top == 1) {
        decodeShortTail(stream, state, 0x1c, 14, w >> 19);
        return;
    }
    if ((int)top >= 1) {
        if (top >= 8) {
            decodeBig(stream, state, w, top);
        } else if (top >= 4) {
            decodeShortTail(stream, state, 0x14, 11, w >> 22);
        } else {
            decodeShortTail(stream, state, 0x18, 13, w >> 20);
        }
        return;
    }
    if ((w << 8) & 0x80000000u) {
        decodeShortTail(stream, state, 0x20, 15, extrwi32(w, 5, 9));
    } else if ((w << 9) & 0x80000000u) {
        decodeShortTail(stream, state, 0x24, 16, extrwi32(w, 5, 10));
    } else {
        decodeShortTail(stream, state, 0x28, 17, extrwi32(w, 5, 11));
    }
}

static void emitCore(void* stream, void* state, int idx, unsigned int coef, int neg) {
    unsigned char* qTable = (unsigned char*)ptrAt(state, 0x20);
    unsigned int prod = (unsigned int)qTable[idx] * coef;
    int v = (int)prod >> 4;
    unsigned int t = ((unsigned int)v - 1u) | 1u;
    if (neg) {
        t = 0u - t;
    }
    float* scaleTable = (float*)ptrAt(stream, 0x34);
    float scale = scaleTable[idx];
    float* dest = (float*)ptrAt(state, 0x1c);
    dest[idx] = (float)(int)t * scale;
}
static void emitSimple(void* stream, void* state, int idx, int mult, int neg) {
    setWord(state, 0x14, idx);
    unsigned int coef = (unsigned int)mult * (unsigned int)wordAt(state, 0x24);
    emitCore(stream, state, wordAt(state, 0x14), coef, neg);
}
static void emitVariable(void* stream, void* state, int idx) {
    setWord(state, 0x14, idx);
    int mag = wordAt(state, 0x4);
    int sign = wordAt(state, 0x8);
    unsigned int coef = (unsigned int)((mag << 1) + 1) * (unsigned int)wordAt(state, 0x24);
    emitCore(stream, state, wordAt(state, 0x14), coef, sign != 0);
}

// kind: 0 = loop, 1 = finish after the samples, 2 = re-decode then one
// variable sample (refill first), 3 = big-table 0x40 decode then one
// variable sample (refill after), 4 = consume two bits and finish.
struct CaseDesc {
    int kind;
    int bits;
    int count;
    int off0;
    int off1;
    int adv0;
    int adv1;
    int mult0;
    int mult1;
    int neg0;
    int neg1;
};

static const CaseDesc kCases[256] = {
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 0 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 1 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 2 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 3 */,
        {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 4 */,
        {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 5 */,
        {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 6 */,
        {3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 7 */,
        {0, 8, 1, 3, 0, 3, 0, 5, 0, 0, 0} /* 8 */,
        {0, 8, 1, 3, 0, 3, 0, 5, 0, 1, 0} /* 9 */,
        {0, 8, 1, 10, 0, 10, 0, 3, 0, 0, 0} /* 10 */,
        {0, 8, 1, 10, 0, 10, 0, 3, 0, 1, 0} /* 11 */,
        {0, 8, 1, 1, 0, 1, 0, 9, 0, 0, 0} /* 12 */,
        {0, 8, 1, 1, 0, 1, 0, 9, 0, 1, 0} /* 13 */,
        {0, 8, 1, 9, 0, 9, 0, 3, 0, 0, 0} /* 14 */,
        {0, 8, 1, 9, 0, 9, 0, 3, 0, 1, 0} /* 15 */,
        {0, 7, 1, 8, 0, 8, 0, 3, 0, 0, 0} /* 16 */,
        {0, 7, 1, 8, 0, 8, 0, 3, 0, 0, 0} /* 17 */,
        {0, 7, 1, 8, 0, 8, 0, 3, 0, 1, 0} /* 18 */,
        {0, 7, 1, 8, 0, 8, 0, 3, 0, 1, 0} /* 19 */,
        {0, 7, 1, 7, 0, 7, 0, 3, 0, 0, 0} /* 20 */,
        {0, 7, 1, 7, 0, 7, 0, 3, 0, 0, 0} /* 21 */,
        {0, 7, 1, 7, 0, 7, 0, 3, 0, 1, 0} /* 22 */,
        {0, 7, 1, 7, 0, 7, 0, 3, 0, 1, 0} /* 23 */,
        {0, 7, 1, 2, 0, 2, 0, 5, 0, 0, 0} /* 24 */,
        {0, 7, 1, 2, 0, 2, 0, 5, 0, 0, 0} /* 25 */,
        {0, 7, 1, 2, 0, 2, 0, 5, 0, 1, 0} /* 26 */,
        {0, 7, 1, 2, 0, 2, 0, 5, 0, 1, 0} /* 27 */,
        {0, 7, 1, 6, 0, 6, 0, 3, 0, 0, 0} /* 28 */,
        {0, 7, 1, 6, 0, 6, 0, 3, 0, 0, 0} /* 29 */,
        {0, 7, 1, 6, 0, 6, 0, 3, 0, 1, 0} /* 30 */,
        {0, 7, 1, 6, 0, 6, 0, 3, 0, 1, 0} /* 31 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 32 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 33 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 34 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 35 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 36 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 37 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 38 */,
        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 39 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 0, 0} /* 40 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 0, 0} /* 41 */,
        {1, 8, 1, 1, 0, 0, 0, 7, 0, 0, 0} /* 42 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 0, 0} /* 43 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 1, 0} /* 44 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 1, 0} /* 45 */,
        {1, 8, 1, 1, 0, 0, 0, 7, 0, 1, 0} /* 46 */,
        {0, 6, 1, 1, 0, 1, 0, 7, 0, 1, 0} /* 47 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 0, 0} /* 48 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 0, 0} /* 49 */,
        {1, 8, 1, 5, 0, 0, 0, 3, 0, 0, 0} /* 50 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 0, 0} /* 51 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 1, 0} /* 52 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 1, 0} /* 53 */,
        {1, 8, 1, 5, 0, 0, 0, 3, 0, 1, 0} /* 54 */,
        {0, 6, 1, 5, 0, 5, 0, 3, 0, 1, 0} /* 55 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 0, 0} /* 56 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 0, 0} /* 57 */,
        {1, 8, 1, 4, 0, 0, 0, 3, 0, 0, 0} /* 58 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 0, 0} /* 59 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 1, 0} /* 60 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 1, 0} /* 61 */,
        {1, 8, 1, 4, 0, 0, 0, 3, 0, 1, 0} /* 62 */,
        {0, 6, 1, 4, 0, 4, 0, 3, 0, 1, 0} /* 63 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 0, 0} /* 64 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 0, 0} /* 65 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 0, 0} /* 66 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 0, 0} /* 67 */,
        {1, 7, 1, 1, 0, 0, 0, 5, 0, 0, 0} /* 68 */,
        {1, 7, 1, 1, 0, 0, 0, 5, 0, 0, 0} /* 69 */,
        {0, 8, 2, 1, 2, 0, 2, 5, 3, 0, 0} /* 70 */,
        {0, 8, 2, 1, 2, 0, 2, 5, 3, 0, 1} /* 71 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 1, 0} /* 72 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 1, 0} /* 73 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 1, 0} /* 74 */,
        {0, 5, 1, 1, 0, 1, 0, 5, 0, 1, 0} /* 75 */,
        {1, 7, 1, 1, 0, 0, 0, 5, 0, 1, 0} /* 76 */,
        {1, 7, 1, 1, 0, 0, 0, 5, 0, 1, 0} /* 77 */,
        {0, 8, 2, 1, 2, 0, 2, 5, 3, 1, 0} /* 78 */,
        {0, 8, 2, 1, 2, 0, 2, 5, 3, 1, 1} /* 79 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 0, 0} /* 80 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 0, 0} /* 81 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 0, 0} /* 82 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 0, 0} /* 83 */,
        {1, 7, 1, 3, 0, 0, 0, 3, 0, 0, 0} /* 84 */,
        {1, 7, 1, 3, 0, 0, 0, 3, 0, 0, 0} /* 85 */,
        {0, 8, 2, 3, 4, 0, 4, 3, 3, 0, 0} /* 86 */,
        {0, 8, 2, 3, 4, 0, 4, 3, 3, 0, 1} /* 87 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 1, 0} /* 88 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 1, 0} /* 89 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 1, 0} /* 90 */,
        {0, 5, 1, 3, 0, 3, 0, 3, 0, 1, 0} /* 91 */,
        {1, 7, 1, 3, 0, 0, 0, 3, 0, 1, 0} /* 92 */,
        {1, 7, 1, 3, 0, 0, 0, 3, 0, 1, 0} /* 93 */,
        {0, 8, 2, 3, 4, 0, 4, 3, 3, 1, 0} /* 94 */,
        {0, 8, 2, 3, 4, 0, 4, 3, 3, 1, 1} /* 95 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 96 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 97 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 98 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 99 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 100 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 0, 0} /* 101 */,
        {0, 8, 2, 2, 4, 0, 4, 3, 3, 0, 0} /* 102 */,
        {0, 8, 2, 2, 4, 0, 4, 3, 3, 0, 1} /* 103 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 0, 0} /* 104 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 0, 0} /* 105 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 0, 0} /* 106 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 0, 0} /* 107 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 0, 0} /* 108 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 0, 0} /* 109 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 0, 1} /* 110 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 0, 1} /* 111 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 112 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 113 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 114 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 115 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 116 */,
        {0, 4, 1, 2, 0, 2, 0, 3, 0, 1, 0} /* 117 */,
        {0, 8, 2, 2, 4, 0, 4, 3, 3, 1, 0} /* 118 */,
        {0, 8, 2, 2, 4, 0, 4, 3, 3, 1, 1} /* 119 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 1, 0} /* 120 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 1, 0} /* 121 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 1, 0} /* 122 */,
        {1, 6, 1, 2, 0, 0, 0, 3, 0, 1, 0} /* 123 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 1, 0} /* 124 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 1, 0} /* 125 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 1, 1} /* 126 */,
        {0, 7, 2, 2, 3, 0, 3, 3, 3, 1, 1} /* 127 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 128 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 129 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 130 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 131 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 132 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 133 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 134 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 135 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 136 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 137 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 138 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 139 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 140 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 141 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 142 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 143 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 144 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 145 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 146 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 147 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 148 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 149 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 150 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 151 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 152 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 153 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 154 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 155 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 156 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 157 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 158 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 159 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 160 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 161 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 162 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 163 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 164 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 165 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 166 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 167 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 168 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 169 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 170 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 171 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 172 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 173 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 174 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 175 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 176 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 177 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 178 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 179 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 180 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 181 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 182 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 183 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 184 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 185 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 186 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 187 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 188 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 189 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 190 */,
        {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0} /* 191 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 192 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 193 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 194 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 195 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 196 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 197 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 198 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 0, 0} /* 199 */,
        {0, 8, 2, 1, 2, 0, 2, 3, 5, 0, 0} /* 200 */,
        {0, 8, 2, 1, 2, 0, 2, 3, 5, 0, 1} /* 201 */,
        {0, 8, 2, 1, 4, 0, 4, 3, 3, 0, 0} /* 202 */,
        {0, 8, 2, 1, 4, 0, 4, 3, 3, 0, 1} /* 203 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 0, 0} /* 204 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 0, 0} /* 205 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 0, 1} /* 206 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 0, 1} /* 207 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 208 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 209 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 210 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 211 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 212 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 213 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 214 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 0, 0} /* 215 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 0} /* 216 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 0} /* 217 */,
        {1, 8, 2, 1, 2, 0, 0, 3, 3, 0, 0} /* 218 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 0} /* 219 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 1} /* 220 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 1} /* 221 */,
        {1, 8, 2, 1, 2, 0, 0, 3, 3, 0, 1} /* 222 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 0, 1} /* 223 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 224 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 225 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 226 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 227 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 228 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 229 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 230 */,
        {0, 3, 1, 1, 0, 1, 0, 3, 0, 1, 0} /* 231 */,
        {0, 8, 2, 1, 2, 0, 2, 3, 5, 1, 0} /* 232 */,
        {0, 8, 2, 1, 2, 0, 2, 3, 5, 1, 1} /* 233 */,
        {0, 8, 2, 1, 4, 0, 4, 3, 3, 1, 0} /* 234 */,
        {0, 8, 2, 1, 4, 0, 4, 3, 3, 1, 1} /* 235 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 1, 0} /* 236 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 1, 0} /* 237 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 1, 1} /* 238 */,
        {0, 7, 2, 1, 3, 0, 3, 3, 3, 1, 1} /* 239 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 240 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 241 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 242 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 243 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 244 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 245 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 246 */,
        {1, 5, 1, 1, 0, 0, 0, 3, 0, 1, 0} /* 247 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 0} /* 248 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 0} /* 249 */,
        {1, 8, 2, 1, 2, 0, 0, 3, 3, 1, 0} /* 250 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 0} /* 251 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 1} /* 252 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 1} /* 253 */,
        {1, 8, 2, 1, 2, 0, 0, 3, 3, 1, 1} /* 254 */,
        {0, 6, 2, 1, 2, 0, 2, 3, 3, 1, 1} /* 255 */
};

static int finishDecode(void* stream, void* state, CriBits* bits) {
    setWord(stream, 0x0, (int)bits->hi);
    setWord(stream, 0x4, (int)bits->lo);
    setWord(stream, 0x8, bits->pos);
    *(unsigned int**)((char*)stream + 0xc) = bits->next;
    int result = wordAt(state, 0x14);
    if (result != wordAt(state, 0x10)) {
        result = -result;
    }
    setWord(state, 0x14, result);
    return result;
}

extern "C" int fn_801BD824(void* stream, void* state) {
    double* out64 = (double*)ptrAt(state, 0x1c);
    int i;
    for (i = 0; i < 32; i++) {
        out64[i] = 0.0;
    }

    CriBits bits;
    bits.lo = (unsigned int)wordAt(stream, 0x4);
    bits.pos = wordAt(stream, 0x8);
    bits.next = (unsigned int*)ptrAt(stream, 0xc);
    bits.entry = 0;
    unsigned int hi0 = (unsigned int)wordAt(stream, 0x0);
    unsigned int peek = hi0;
    if (bits.pos != 0) {
        peek |= srw32(bits.lo, (unsigned int)(32 - bits.pos));
    }
    decodeSymbol(stream, state, peek);
    {
        int added = wordAt(state, 0xc);
        bits.pos += added;
        if (bits.pos < 32) {
            bits.hi = slw32(hi0, (unsigned int)added);
        } else {
            bits.pos -= 32;
            bits.hi = slw32(bits.lo, (unsigned int)bits.pos);
            bits.lo = *bits.next;
            bits.next++;
        }
    }
    bits.entry = (unsigned char*)ptrAt(stream, 0x2c) + wordAt(state, 0x0);
    {
        int firstIdx = scharVal(bits.entry[0]);
        setWord(state, 0x10, firstIdx);
        emitVariable(stream, state, firstIdx);
    }

    for (;;) {
        unsigned int pk = peekBits(&bits);
        const CaseDesc* desc = &kCases[pk >> 24];
        if (desc->kind == 2) {
            decodeSymbol(stream, state, pk);
            advanceBits(&bits, wordAt(state, 0xc));
            bits.entry += wordAt(state, 0x0);
            {
                int idx = scharVal(bits.entry[1]);
                bits.entry += 1;
                emitVariable(stream, state, idx);
            }
        } else if (desc->kind == 3) {
            decodeBig40(state, pk << 1);
            bits.entry += wordAt(state, 0x0);
            {
                int idx = scharVal(bits.entry[1]);
                bits.entry += 1;
                emitVariable(stream, state, idx);
            }
            advanceBits(&bits, wordAt(state, 0xc));
        } else if (desc->kind == 4) {
            advanceBits(&bits, 2);
            return finishDecode(stream, state, &bits);
        } else {
            int si;
            bits.pos += desc->bits;
            for (si = 0; si < desc->count; si++) {
                int off = si == 0 ? desc->off0 : desc->off1;
                int adv = si == 0 ? desc->adv0 : desc->adv1;
                int mult = si == 0 ? desc->mult0 : desc->mult1;
                int neg = si == 0 ? desc->neg0 : desc->neg1;
                int idx = scharVal(bits.entry[off]);
                if (adv != 0) {
                    bits.entry += adv;
                }
                emitSimple(stream, state, idx, mult, neg);
            }
            refillBits(&bits, desc->bits);
            if (desc->kind == 1) {
                return finishDecode(stream, state, &bits);
            }
        }
    }
}
