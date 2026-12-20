// REL unit .text 0xA99C..0xC018: bit-stream writer (little-endian bit order,
// stream = {+4 byte buffer, +8 capacity in bits, +0x10 write position in bits})
// and a serializer of a 0x48-byte settings record into it.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct BitStream {
    int pad0;
    unsigned char* buf;
    unsigned capBits;
    int padC;
    unsigned pos;
};

struct FlagRec {
    int pad0;
    unsigned char flag;
};

struct SettingsRec {
    int pad0;
    unsigned f04;
    unsigned f08;
    unsigned f0C;
    unsigned f10;
    unsigned f14;
    unsigned f18;
    unsigned f1C;
    unsigned f20;
    unsigned f24;
    unsigned f28;
    unsigned f2C;
    unsigned f30;
    unsigned char b34;
    unsigned f38;
    unsigned char b3C;
    unsigned f40;
    unsigned char b44;
};

extern "C" unsigned fn_1_80D60(int, int);
extern "C" int lbl_1_bss_1ED2C;

static inline void putBit(BitStream* bs, int v) {
    unsigned p = bs->pos;
    if (p + 1 <= bs->capBits) {
        bs->pos = p + 1;
        if ((unsigned char)v != 0) {
            unsigned char* q = bs->buf + (p >> 3);
            *q = *q | (unsigned char)(1 << (p & 7));
        } else {
            unsigned char* q = bs->buf + (p >> 3);
            *q = *q & (unsigned char)~(1 << (p & 7));
        }
    }
}

// Writes the low `n` bits of `v`, least significant byte first.
static inline void putBits(BitStream* bs, unsigned v, unsigned n) {
    unsigned dst = bs->pos;
    if (dst + n <= bs->capBits) {
        unsigned char tmp[4];
        tmp[0] = (unsigned char)v;
        tmp[1] = (unsigned char)(v >> 8);
        tmp[2] = (unsigned char)(v >> 16);
        tmp[3] = (unsigned char)(v >> 24);
        unsigned left = n;
        unsigned src = 0;
        while (left != 0) {
            unsigned sbit = src & 7;
            unsigned dbit = dst & 7;
            unsigned cnt = 8 - sbit;
            unsigned room = 8 - dbit;
            if (left < cnt) {
                cnt = left;
            }
            if (cnt < room) {
                room = cnt;
            }
            unsigned char keep;
            if (room == 8) {
                keep = 0;
            } else {
                keep = bs->buf[dst >> 3] & ~(((1 << room) - 1) << dbit);
            }
            bs->buf[dst >> 3] = keep;
            unsigned char bits;
            if (room == 8) {
                bits = tmp[src >> 3];
            } else {
                bits = ((1 << room) - 1) & (tmp[src >> 3] >> sbit);
            }
            src += room;
            dst += room;
            bs->buf[(dst - room) >> 3] |= bits << dbit;
            left -= room;
        }
        bs->pos += n;
    }
}

// Same, with a whole-byte fast path when the position is byte aligned.
static inline void putBitsAligned(BitStream* bs, unsigned v, unsigned n) {
    unsigned dst = bs->pos;
    if (dst + n <= bs->capBits) {
        unsigned char tmp[4];
        tmp[0] = (unsigned char)v;
        tmp[1] = (unsigned char)(v >> 8);
        tmp[2] = (unsigned char)(v >> 16);
        tmp[3] = (unsigned char)(v >> 24);
        unsigned left = n;
        unsigned src = 0;
        if ((dst & 7) == 0) {
            unsigned whole = n >> 3;
            if (whole != 0) {
                left = n & 7;
                unsigned i = 0;
                unsigned d = dst >> 3;
                while (i < whole) {
                    bs->buf[d] = tmp[i];
                    i++;
                    d++;
                }
                dst = d * 8;
                src = i * 8;
            }
        }
        while (left != 0) {
            unsigned sbit = src & 7;
            unsigned dbit = dst & 7;
            unsigned cnt = 8 - sbit;
            unsigned room = 8 - dbit;
            if (left < cnt) {
                cnt = left;
            }
            if (cnt < room) {
                room = cnt;
            }
            unsigned char keep;
            if (room == 8) {
                keep = 0;
            } else {
                keep = bs->buf[dst >> 3] & ~(((1 << room) - 1) << dbit);
            }
            bs->buf[dst >> 3] = keep;
            unsigned char bits;
            if (room == 8) {
                bits = tmp[src >> 3];
            } else {
                bits = ((1 << room) - 1) & (tmp[src >> 3] >> sbit);
            }
            src += room;
            dst += room;
            bs->buf[(dst - room) >> 3] |= bits << dbit;
            left -= room;
        }
        bs->pos += n;
    }
}

extern "C" void fn_1_AA38(BitStream* bs, int value, unsigned n);

// Writes one flag bit taken from byte +4 of `src`.
extern "C" void fn_1_A99C(FlagRec* src, BitStream* bs) {
    putBit(bs, src->flag);
}

extern "C" void fn_1_AA08(SettingsRec* src, BitStream* bs) {
    fn_1_AA38(bs, src->f04, 6);
}

// Sign-magnitude: magnitude bits first, then one sign bit (1 = negative).
extern "C" void fn_1_AA38(BitStream* bs, int value, unsigned n) {
    if (value < 0) {
        putBitsAligned(bs, -value, n);
        unsigned p = bs->pos;
        if (p + 1 <= bs->capBits) {
            bs->pos = p + 1;
            unsigned char* q = bs->buf + (p >> 3);
            *q = *q | (unsigned char)(1 << (p & 7));
        }
    } else {
        putBitsAligned(bs, value, n);
        unsigned p = bs->pos;
        if (p + 1 <= bs->capBits) {
            bs->pos = p + 1;
            unsigned char* q = bs->buf + (p >> 3);
            *q = *q & (unsigned char)~(1 << (p & 7));
        }
    }
}

extern "C" void fn_1_ADA4(SettingsRec* r, BitStream* bs) {
    putBits(bs, r->f40, 3);
    putBits(bs, r->f04, 5);
    putBits(bs, r->f08, 5);
    putBits(bs, r->f0C, 4);
    putBits(bs, r->f10, 5);
    putBits(bs, r->f14, 4);
    putBits(bs, r->f28, 6);
    putBits(bs, r->f2C, 5);
    putBits(bs, r->f30, 10);
    putBit(bs, r->b34);
    putBits(bs, r->f38, 32);
    putBits(bs, r->f18, 6);
    putBits(bs, r->f1C, 5);
    putBits(bs, r->f20, 5);
    putBits(bs, r->f24, 5);
    putBit(bs, r->b3C);
    putBit(bs, r->b44);
    unsigned count = r->f14;
    for (int i = 0; i < (int)count; i++) {
        putBits(bs, fn_1_80D60(lbl_1_bss_1ED2C, i), 6);
    }
}
