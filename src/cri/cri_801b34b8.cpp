// CRI MPS/GC MPEG-1 video decoder block (.text 0x801B34B8..0x801B4E7C): block
// reconstruction (residual add with clip table, motion-compensation
// dispatch), the macroblock-header loops of the three picture types and the
// motion-vector VLC reader. Surrounding range: CRI middleware
// (docs/CENSUS.md). Flags: cflags_zlib + `-use_lmw_stmw on` in configure.py
// (GC/2.7, the CRI decoder family of cri_801b2968.cpp).
//
// `self` is the big CRI decoder context; its layout is not recovered, fields
// are reached by fixed byte offsets (same convention as cri_801bce54.cpp).
// Bit reader state lives in self+0x00 (window word), +0x04 (next word),
// +0x08 (bits already consumed from the window, 0..31) and +0x0C (pointer to
// the following stream word). The window word keeps the unread bits at the
// top and zeros below; the next 32 bits are `w0 | w1 >> (32 - pos)`.
//
// Retail keeps the reader in registers inside the macroblock loops and
// spills it to self+0..0xC around every callback; the helpers below do the
// same through a local struct. Stream words are read as 32-bit units, so the
// bit order is the GameCube's big-endian one (same as retail).

extern "C" {
extern void (*lbl_8027DE18[8])(void*);
extern short* lbl_8027F8F4;
extern short* lbl_8027F8F8;
extern short* lbl_8027F8FC;
extern short* lbl_8027F900;
extern short* lbl_8027F904;
extern short* lbl_8027F908;
extern short* lbl_8027F90C;
extern short* lbl_8027F910;
extern short* lbl_8027F914;
extern short* lbl_8027F918;
extern short* lbl_8027F91C;

void fn_801AB328(void* src, int n, void* dst, void* rest);
void fn_801B2FCC(void* a, void* tmp, void* b);
void fn_801B3230(void* dst, void* blk, int mask);
int fn_801B6274(void* stream);
void fn_801B923C(void* ctx);
void fn_801CB2B0(void* ctx);
}

typedef unsigned int u32;
typedef unsigned char u8;

static inline int wordAt(const void* b, int off) {
    return *(const int*)((const char*)b + off);
}
static inline void setWord(void* b, int off, int v) {
    *(int*)((char*)b + off) = v;
}
static inline short halfAt(const void* b, int off) {
    return *(const short*)((const char*)b + off);
}
typedef void (*SelfFn)(void*);
static inline void callSelf(void* self, int off) {
    (*(SelfFn*)((char*)self + off))(self);
}

// Two-word range filled by the stream object's slot 6 / consumed by 7.
struct Range {
    int a, b;
};

struct BitReader {
    u32 w0, w1;
    int pos;
    u32* ptr;
};

// Macro forms of peek/skip: fn_801B4708 must stay an out-of-line call, which
// needs `#pragma dont_inline on` around it and that also stops every helper
// call inside it from inlining.
#define BIT_PEEK(r, n) \
    (((r).w0 >> (32 - (n))) | ((r).pos > 32 - (n) ? (r).w1 >> (64 - (n) - (r).pos) : 0u))
#define BIT_SKIP(r, n)                    \
    do {                                  \
        (r).pos += (n);                   \
        if ((r).pos >= 32) {              \
            (r).pos -= 32;                \
            (r).w0 = (r).w1 << (r).pos;   \
            (r).w1 = *(r).ptr++;          \
        } else {                          \
            (r).w0 <<= (n);               \
        }                                 \
    } while (0)
#define W(b, off) (*(int*)((char*)(b) + (off)))

static inline u32 bitPeek(const BitReader& r, int n) {
    return BIT_PEEK(r, n);
}
static inline void bitSkip(BitReader& r, int n) {
    BIT_SKIP(r, n);
}
static inline void bitLoad(BitReader& r, const void* self, int extra) {
    u32 a = (u32)wordAt(self, 0x12C8);
    u32* base = (u32*)(a & ~3u);
    int off = (int)(a - (u32)base);
    r.w0 = base[0] << (off * 8);
    r.w1 = base[1];
    r.ptr = base + 2;
    r.pos = off * 8;
    bitSkip(r, extra);
}
static inline void bitSpill(const BitReader& r, void* self) {
    setWord(self, 0, (int)r.w0);
    setWord(self, 4, (int)r.w1);
    setWord(self, 8, r.pos);
    setWord(self, 0xC, (int)r.ptr);
}
static inline void bitFill(BitReader& r, const void* self) {
    r.w0 = (u32)wordAt(self, 0);
    r.w1 = (u32)wordAt(self, 4);
    r.pos = wordAt(self, 8);
    r.ptr = (u32*)wordAt(self, 0xC);
}
// Bytes consumed from the stream window start (retail: whole bytes of the
// bit position plus the word pointer, minus the two prefetched words).
static inline int bitBytes(const BitReader& r, const void* self) {
    return (int)(char*)r.ptr + (r.pos >> 3) - 8 - wordAt(self, 0x12C8);
}

static inline void* vslot(void* s, int off) {
    return *(void**)(*(char**)s + off);
}
// stream->slot6(stream, 1, 0x7FFFFFFF, range)
static inline void streamGet(void* s, void* range) {
    ((void (*)(void*, int, int, void*))vslot(s, 0x18))(s, 1, 0x7FFFFFFF, range);
}
// stream->slot8(stream, 0, range); stream->slot7(stream, 1, rest)
static inline void streamPut(void* s, void* self, Range* rest) {
    ((void (*)(void*, int, void*))vslot(s, 0x20))(s, 0, (char*)self + 0x12C8);
    ((void (*)(void*, int, void*))vslot(s, 0x1C))(s, 1, rest);
}

// Per-macroblock-row counter hook: when the counter at +0x12F4 runs out,
// reload it from +0x1AC and call the hook at +0x1B0 with the word at +0x1B4.
static inline void tickCounter(void* self) {
    int n = wordAt(self, 0x12F4) - 1;
    setWord(self, 0x12F4, n);
    if (n <= 0) {
        setWord(self, 0x12F4, wordAt(self, 0x1AC));
        (*(void (**)(int))((char*)self + 0x1B0))(wordAt(self, 0x1B4));
    }
}

// Start of a picture's slice data: ask the stream for its window and load
// the bit reader at the saved bit offset in +0x12D0.
static inline void beginSlice(void* self, void* stream, BitReader& r) {
    streamGet(stream, (char*)self + 0x12C8);
    bitLoad(r, self, wordAt(self, 0x12D0));
}

// End of the decode loop: remember the bit offset, return the unused tail to
// the stream and let fn_801B6274 finish.
static inline int endSlice(void* self, void* stream, BitReader& r) {
    Range rest;
    setWord(self, 0x12D0, r.pos & 7);
    fn_801AB328((char*)self + 0x12C8, bitBytes(r, self), (char*)self + 0x12C8, &rest);
    streamPut(stream, self, &rest);
    return fn_801B6274(stream);
}

// When fewer than 0x800 bytes remain in the stream window, hand the consumed
// part back and fetch the next window; the reader restarts at the same bit
// offset inside the byte.
static inline void maybeRefill(void* self, void* stream, BitReader& r) {
    int bits = r.pos & 7;
    int used = bitBytes(r, self);
    if (wordAt(self, 0x12CC) - used <= 0x800) {
        Range rest;
        fn_801AB328((char*)self + 0x12C8, used, (char*)self + 0x12C8, &rest);
        streamPut(stream, self, &rest);
        streamGet(stream, (char*)self + 0x12C8);
        bitLoad(r, self, bits);
    }
}

// Macroblock address increment VLC (escape codes 0x22 / 0x23 / error 0x24).
// Returns the increment, or -2 on error. Also stores +0x310 (macroblock type
// bits from the table entry).
static inline int decodeAddrInc(BitReader& r, void* self, short* lo, short* hi, int nbits) {
    int prev = wordAt(self, 0x308);
    for (;;) {
        u32 v = bitPeek(r, nbits);
        int e = (v >> (nbits - 4)) == 0 ? lo[v] : hi[v >> 6];
        int val;
        bitSkip(r, e & 0xF);
        val = (e >> 4) & 0x3F;
        if (val == 0x22) continue;
        if (val == 0x23) {
            setWord(self, 0x308, wordAt(self, 0x308) + 0x21);
            continue;
        }
        if (val == 0x24) return -2;
        setWord(self, 0x308, wordAt(self, 0x308) + val);
        setWord(self, 0x310, (int)((u32)e >> 10));
        if (wordAt(self, 0x308) > wordAt(self, 0x30C)) return -2;
        return wordAt(self, 0x308) - prev;
    }
}

// Table entry layout of the 1-code lookups: (value << 8) | length.
static inline int tableValue(BitReader& r, short* tbl, int nbits) {
    int e = tbl[bitPeek(r, nbits)];
    bitSkip(r, e & 0xFF);
    return e;
}

// Retail fn_801B34B8: for each of the six 8x8 blocks, add the 16-bit residual
// onto the prediction through the byte clip table when the top bit of the
// (shifting) coded mask is set, then copy the block to dst.
#pragma dont_inline on
extern "C" void fn_801B34B8(u8* dst, void* blk, int mask) {
    u8* src = *(u8**)((char*)blk + 8);
    short* res = *(short**)((char*)blk + 4);
    u8* clip = *(u8**)blk;
    int i, k;
    for (i = 0; i < 6; i++) {
        if (mask >= 0) {
            res += 64;
        } else {
            for (k = 0; k < 8; k++) {
                src[0] = clip[src[0] + res[0]];
                src[1] = clip[src[1] + res[1]];
                src[2] = clip[src[2] + res[2]];
                src[3] = clip[src[3] + res[3]];
                src[4] = clip[src[4] + res[4]];
                src[5] = clip[src[5] + res[5]];
                src[6] = clip[src[6] + res[6]];
                src[7] = clip[src[7] + res[7]];
                res += 8;
                src += 8;
            }
            src -= 64;
        }
        for (k = 0; k < 8; k++) ((double*)dst)[k] = ((double*)src)[k];
        dst += 0x40;
        src += 0x40;
        mask <<= 1;
    }
}
#pragma dont_inline reset

// Retail fn_801B35F0: motion compensation of one macroblock into dst. The
// callback at +0x290 fills `refs` (two reference plane pointers) from the
// word at +0x308; retail passes r5/r6/r7 through unchanged, so the callback
// receives (self, mb, refs, geom, mv) with the caller's own arguments.
// Luma (two calls) and chroma (four calls) kernels are picked from
// lbl_8027DE18 by the half-pel bits of the motion vector (+0x18/+0x1C).
typedef void (*McbFn)(void* self, int mb, void* refs, void* geom, void* mv);
#pragma dont_inline on
extern "C" void fn_801B35F0(void* self, u8* dst, void* refs, void* geom, void* mv) {
    int mode = W(self, 0x19C);
    int stride = (*(short*)((char*)(geom) + (0xC)));
    int cstride = (*(short*)((char*)(geom) + (0xE)));
    int x, y, xh, yh, lumaIdx, chromaIdx, mask, hx, hy;
    char* c = (char*)self + 0xCC;
    int lumaOff, chromaOff;
    u8* src;
    void (*lumaFn)(void*);
    void (*chromaFn)(void*);
    ((McbFn)W(self, 0x290))(self, W(self, 0x308), refs, geom, mv);
    x = W(mv, 0x18);
    y = W(mv, 0x1C);
    xh = x / 2;
    yh = y / 2;
    hx = xh & 1;
    hy = x & 1;
    lumaIdx = ((yh & 1) << 1) + hx;
    chromaIdx = ((y & 1) << 1) + hy;
    lumaFn = lbl_8027DE18[mode * 4 + lumaIdx];
    chromaFn = lbl_8027DE18[mode * 4 + chromaIdx];
    lumaOff = (xh >> 1) + (yh >> 1) * stride;
    chromaOff = (x >> 1) + (y >> 1) * cstride;
    mask = mode != 0 ? -1 : 0;
    W(c, 0x20) = (stride);
    W(c, 0x18) = ((int)dst);
    src = (u8*)(W(geom, 0) + lumaOff + W(refs, 0));
    W(c, 0x24) = ((int)src);
    W(c, 0x28) = ((int)(src + (hx & mask) + stride));
    lumaFn(c);
    W(c, 0x18) = ((int)dst + 0x40);
    src = (u8*)(W(geom, 4) + lumaOff + W(refs, 0));
    W(c, 0x24) = ((int)src);
    W(c, 0x28) = ((int)(src + (hx & mask) + stride));
    lumaFn(c);
    W(c, 0x20) = (cstride);
    W(c, 0x18) = ((int)dst + 0x80);
    src = (u8*)(W(geom, 8) + (W(refs, 4) + chromaOff));
    W(c, 0x24) = ((int)src);
    W(c, 0x28) = ((int)(src + (hy & mask) + cstride));
    chromaFn(c);
    W(c, 0x18) = ((int)dst + 0xC0);
    W(c, 0x24) = (W(c, 0x24) + 8);
    W(c, 0x28) = (W(c, 0x28) + 8);
    chromaFn(c);
    W(c, 0x18) = ((int)dst + 0x100);
    W(c, 0x24) = (W(c, 0x24) + (cstride - 1) * 8);
    W(c, 0x28) = (W(c, 0x28) + (cstride - 1) * 8);
    chromaFn(c);
    W(c, 0x18) = ((int)dst + 0x140);
    W(c, 0x24) = (W(c, 0x24) + 8);
    W(c, 0x28) = (W(c, 0x28) + 8);
    chromaFn(c);
}
#pragma dont_inline reset

// Retail fn_801B382C: bidirectional prediction of one macroblock: the two
// reference streams (+0x234/+0x2C0 and +0x244/+0x2E4) are predicted into the
// work area at +0x118/+0x11C, then the residual pass fn_801B3230 runs on
// the shared work buffer.
extern "C" void fn_801B382C(void* self) {
    char* s = (char*)self;
    int refs[2];
    int buf = wordAt(self, 0x254);
    fn_801B35F0(self, (u8*)wordAt(self, 0x118), refs, s + 0x234, s + 0x2C0);
    fn_801B35F0(self, (u8*)wordAt(self, 0x11C), refs, s + 0x244, s + 0x2E4);
    setWord(self, 0x254, buf + 0x180);
    fn_801B3230((void*)buf, s + 0x110, wordAt(self, 0x314));
}

// Retail fn_801B38B0: backward prediction only.
extern "C" void fn_801B38B0(void* self) {
    char* s = (char*)self;
    int refs[2];
    int buf;
    fn_801B35F0(self, (u8*)wordAt(self, 0x118), refs, s + 0x244, s + 0x2E4);
    buf = wordAt(self, 0x254);
    setWord(self, 0x254, buf + 0x180);
    fn_801B34B8((u8*)buf, s + 0x110, wordAt(self, 0x314));
}

// Retail fn_801B3910: forward prediction only.
extern "C" void fn_801B3910(void* self) {
    char* s = (char*)self;
    int refs[2];
    int buf;
    fn_801B35F0(self, (u8*)wordAt(self, 0x118), refs, s + 0x234, s + 0x2C0);
    buf = wordAt(self, 0x254);
    setWord(self, 0x254, buf + 0x180);
    fn_801B34B8((u8*)buf, s + 0x110, wordAt(self, 0x314));
}

// Retail fn_801B3970: forward prediction, residual, then fn_801B2FCC on the
// prediction plane and the backward geometry.
extern "C" void fn_801B3970(void* self) {
    char* s = (char*)self;
    int refs[2];
    int buf;
    fn_801B35F0(self, (u8*)wordAt(self, 0x118), refs, s + 0x234, s + 0x2C0);
    buf = wordAt(self, 0x254);
    setWord(self, 0x254, buf + 0x180);
    fn_801B34B8((u8*)buf, s + 0x110, wordAt(self, 0x314));
    fn_801B2FCC((void*)wordAt(self, 0x118), refs, s + 0x244);
}

// Retail fn_801B39EC: intra block reconstruction: clip the six 8x8 residual
// blocks into their destination rows, then copy each destination block
// (eight 8-byte rows spaced by stride & ~7) into the packed buffer dst.
#pragma dont_inline on
extern "C" void fn_801B39EC(short* res, u8* dst, int* blk, u8* clip) {
    int* p = blk + 1;
    int i, r, k;
    for (i = 0; i < 6; i++) {
        u8* d = (u8*)p[0];
        int stride = p[1];
        u8* row;
        p += 2;
        row = d;
        for (r = 0; r < 8; r++) {
            for (k = 0; k < 8; k++) row[k] = clip[res[k]];
            res += 8;
            row += stride;
        }
        row = d;
        for (r = 0; r < 8; r++) {
            for (k = 0; k < 8; k++) dst[r * 8 + k] = row[k];
            row += stride & ~7;
        }
        dst += 0x40;
    }
}
#pragma dont_inline reset

// Retail fn_801B3B48: intra macroblock with the destinations already set up.
extern "C" void fn_801B3B48(void* self) {
    int buf = wordAt(self, 0x254);
    setWord(self, 0x254, buf + 0x180);
    fn_801B39EC((short*)((char*)self + 0x340), (u8*)buf, (int*)((char*)self + 0x154),
                (u8*)wordAt(self, 0x40));
}

// Retail fn_801B3B84: intra macroblock whose destination pointers come from
// the reference callback at +0x290: the callback fills `refs` (retail passes
// r7 uninitialised, it is the caller's leftover; 0 here).
extern "C" void fn_801B3B84(void* self) {
    char* s = (char*)self;
    int refs[2];
    int* d = (int*)(s + 0x120);
    char* geom = s + 0x244;
    int buf = wordAt(self, 0x254);
    setWord(self, 0x254, buf + 0x180);
    ((McbFn)wordAt(self, 0x290))(self, wordAt(self, 0x308), refs, geom, 0);
    d[1] = wordAt(geom, 0) + refs[0];
    d[3] = wordAt(geom, 4) + refs[0];
    d[5] = wordAt(geom, 8) + refs[1];
    d[7] = d[5] + 8;
    d[9] = d[5] + halfAt(geom, 0xE) * 8;
    d[11] = d[9] + 8;
    fn_801B39EC((short*)(s + 0x340), (u8*)buf, d, (u8*)wordAt(self, 0x40));
}

// Retail fn_801B3C60: reset the two prediction mode words.
extern "C" void fn_801B3C60(void* self) {
    int v = wordAt(self, 0x1A4) != 0 ? 4 : -1;
    setWord(self, 0x154, v);
    setWord(self, 0x120, v);
}

// Retail fn_801B3C80: set the prediction mode and the six plane strides.
extern "C" void fn_801B3C80(void* self) {
    int v = wordAt(self, 0x1A4) != 0 ? 4 : -1;
    int* d = (int*)((char*)self + 0x124);
    int y, c;
    setWord(self, 0x120, v);
    y = halfAt(self, 0x250);
    d[1] = y;
    d[3] = y;
    c = halfAt(self, 0x252);
    d[5] = c;
    d[7] = c;
    d[9] = c;
    d[11] = c;
}

// Retail fn_801B3CC0: reset the copy kernels and the six plane descriptors
// (destination = +0xCC0, stride 8).
extern "C" void fn_801B3CC0(void* self) {
    int* d;
    int v;
    fn_801B923C((char*)self + 0xCC);
    fn_801CB2B0((char*)self + 0xCC);
    v = wordAt(self, 0x1A4) != 0 ? 4 : -1;
    d = (int*)((char*)self + 0x158);
    setWord(self, 0x154, v);
    d[0] = (int)((char*)self + 0xCC0);
    d[2] = (int)((char*)self + 0xCC0);
    d[4] = (int)((char*)self + 0xCC0);
    d[6] = (int)((char*)self + 0xCC0);
    d[8] = (int)((char*)self + 0xCC0);
    d[10] = (int)((char*)self + 0xCC0);
    d[1] = 8;
    d[3] = 8;
    d[5] = 8;
    d[7] = 8;
    d[9] = 8;
    d[11] = 8;
}

// Retail fn_801B4708: decode one motion-vector component. tbl: +0 doubles
// the result, +4 residual bit count, +8 sign-extension shift, +0xC range.
// out receives the new vector, last the running predictor. Returns 0, or -1
// for the invalid code (reader left untouched).
#pragma dont_inline on
extern "C" int fn_801B4708(void* self, void* tbl, int* out, int* last) {
    BitReader r;
    int ret = 0;
    int rbits = W(tbl, 4);
    int sext = W(tbl, 8);
    u32 v;
    int e, size;
    r.w0 = (u32)W(self, 0);
    r.w1 = (u32)W(self, 4);
    r.pos = W(self, 8);
    r.ptr = (u32*)W(self, 0xC);
    v = BIT_PEEK(r, 11);
    e = (v >> 7) == 0 ? lbl_8027F8FC[v] : lbl_8027F8F8[v >> 6];
    size = (signed char)e;
    if (size == 0x7F) {
        ret = -1;
    } else {
        BIT_SKIP(r, (e >> 8) & 0xFF);
        if (size == 0) {
            *out = *last;
        } else {
            int sum;
            if (rbits != 0) {
                u32 bits = BIT_PEEK(r, rbits);
                int adj;
                BIT_SKIP(r, rbits);
                size <<= rbits;
                adj = (W(tbl, 0xC) - 1) - (int)bits;
                if (size <= 0)
                    size += adj;
                else
                    size -= adj;
            }
            sum = size + *last;
            *out = (int)((u32)sum << sext) >> sext;
            *last = *out;
        }
        if (W(tbl, 0) != 0) *out <<= 1;
    }
    W(self, 0) = (int)r.w0;
    W(self, 4) = (int)r.w1;
    W(self, 8) = r.pos;
    W(self, 0xC) = (int)r.ptr;
    return ret;
}
#pragma dont_inline reset

// Retail fn_801B48A4: reset the three DC predictors to 0x400.
extern "C" void fn_801B48A4(void* self) {
    setWord(self, 0x318, 0x400);
    setWord(self, 0x320, 0x400);
    setWord(self, 0x31C, 0x400);
}

// Retail fn_801B48B8: clear four words at +0x10.
extern "C" void fn_801B48B8(void* p) {
    setWord(p, 0x10, 0);
    setWord(p, 0x14, 0);
    setWord(p, 0x18, 0);
    setWord(p, 0x1C, 0);
}

// Retail fn_801B3D4C: intra-picture slice loop: macroblock address
// increments, two per-macroblock callbacks (+0x29C, +0x2A4) and the
// end-of-slice 1-bit check. Returns fn_801B6274's result.
extern "C" int fn_801B3D4C(void* self, void* stream) {
    BitReader r;
    beginSlice(self, stream, r);
    for (;;) {
        u32 more;
        if (bitPeek(r, 23) == 0) break;
        if (decodeAddrInc(r, self, lbl_8027F91C, lbl_8027F918, 12) == -2) break;
        bitSpill(r, self);
        callSelf(self, 0x29C);
        callSelf(self, 0x2A4);
        tickCounter(self);
        bitFill(r, self);
        more = r.w0 >> 31;
        bitSkip(r, 1);
        if (more != 1) break;
        maybeRefill(self, stream, r);
    }
    return endSlice(self, stream, r);
}

// Shared by fn_801B40F4/fn_801B48D0: optional quantiser scale and motion
// vectors. mvBack (+0x2E4 table) only exists in the P/B loop.
static inline void readQuant(BitReader& r, void* self) {
    setWord(self, 0x2BC, (int)bitPeek(r, 5));
    bitSkip(r, 5);
}
static inline int readMv(BitReader& r, void* self, int tbl, int outX, int outY, int lastX, int lastY) {
    int a, b;
    char* s = (char*)self;
    bitSpill(r, self);
    a = fn_801B4708(self, s + tbl, (int*)(s + outX), (int*)(s + lastX));
    b = fn_801B4708(self, s + tbl, (int*)(s + outY), (int*)(s + lastY));
    bitFill(r, self);
    return a | b;
}
static inline void readCbp(BitReader& r, void* self) {
    int e = lbl_8027F8F4[bitPeek(r, 9)];
    bitSkip(r, e & 0xFF);
    setWord(self, 0x314, (int)(((u32)e & 0xFFF0u) << 16));
}

// Retail fn_801B40F4: P/B-picture slice loop (forward and backward motion
// vectors, coded block pattern, per-type macroblock callback chosen from
// +0x2A8..+0x2B4 by the type's forward/backward bits).
extern "C" int fn_801B40F4(void* self, void* stream) {
    BitReader r;
    int first = 1;
    beginSlice(self, stream, r);
    for (;;) {
        int inc, flags;
        if (bitPeek(r, 23) == 0) break;
        inc = decodeAddrInc(r, self, lbl_8027F90C, lbl_8027F908, 11);
        if (inc == -2) break;
        if (first == 0 && (u32)inc > 1) {
            callSelf(self, 0x298);
            setWord(self, 0x318, 0x400);
            setWord(self, 0x320, 0x400);
            setWord(self, 0x31C, 0x400);
        }
        if ((wordAt(self, 0x310) & 0x20) == 0) {
            int e = lbl_8027F900[bitPeek(r, 6)];
            bitSkip(r, e & 0xFF);
            setWord(self, 0x310, (int)((u32)e >> 8));
        }
        if (wordAt(self, 0x310) & 0x10) readQuant(r, self);
        if (wordAt(self, 0x310) & 0x08) {
            if (readMv(r, self, 0x2C0, 0x2D8, 0x2DC, 0x2D0, 0x2D4) != 0) break;
        }
        if (wordAt(self, 0x310) & 0x04) {
            if (readMv(r, self, 0x2E4, 0x2FC, 0x300, 0x2F4, 0x2F8) != 0) break;
        }
        if (wordAt(self, 0x310) & 0x02)
            readCbp(r, self);
        else
            setWord(self, 0x314, 0);
        bitSpill(r, self);
        flags = wordAt(self, 0x310);
        if (flags & 1) {
            callSelf(self, 0x29C);
            callSelf(self, 0x2A4);
            setWord(self, 0x2D0, 0);
            setWord(self, 0x2D4, 0);
            setWord(self, 0x2D8, 0);
            setWord(self, 0x2DC, 0);
            setWord(self, 0x2F4, 0);
            setWord(self, 0x2F8, 0);
            setWord(self, 0x2FC, 0);
            setWord(self, 0x300, 0);
        } else {
            setWord(self, 0x2A8, wordAt(self, 0x2A8 + (flags & 0xC)));
            if (wordAt(self, 0x314) != 0) callSelf(self, 0x2A0);
            callSelf(self, 0x2A8);
            setWord(self, 0x318, 0x400);
            setWord(self, 0x320, 0x400);
            setWord(self, 0x31C, 0x400);
        }
        tickCounter(self);
        bitFill(r, self);
        maybeRefill(self, stream, r);
        first = 0;
    }
    return endSlice(self, stream, r);
}

// Retail fn_801B48D0: forward-only (P) picture slice loop; same skeleton as
// fn_801B40F4 with a 5-bit type table and the fixed callback at +0x2B0.
extern "C" int fn_801B48D0(void* self, void* stream) {
    BitReader r;
    int first = 1;
    beginSlice(self, stream, r);
    for (;;) {
        int inc, flags;
        if (bitPeek(r, 23) == 0) break;
        inc = decodeAddrInc(r, self, lbl_8027F914, lbl_8027F910, 11);
        if (inc == -2) break;
        if (first == 0 && (u32)inc > 1) {
            callSelf(self, 0x298);
            setWord(self, 0x2D0, 0);
            setWord(self, 0x2D4, 0);
            setWord(self, 0x2D8, 0);
            setWord(self, 0x2DC, 0);
            setWord(self, 0x318, 0x400);
            setWord(self, 0x320, 0x400);
            setWord(self, 0x31C, 0x400);
        }
        if ((wordAt(self, 0x310) & 0x20) == 0) {
            int e = lbl_8027F904[bitPeek(r, 5)];
            bitSkip(r, e & 0xFF);
            setWord(self, 0x310, (int)((u32)e >> 8));
        }
        if (wordAt(self, 0x310) & 0x10) readQuant(r, self);
        if (wordAt(self, 0x310) & 0x08) {
            if (readMv(r, self, 0x2C0, 0x2D8, 0x2DC, 0x2D0, 0x2D4) != 0) break;
        } else {
            setWord(self, 0x2D0, 0);
            setWord(self, 0x2D4, 0);
            setWord(self, 0x2D8, 0);
            setWord(self, 0x2DC, 0);
        }
        if (wordAt(self, 0x310) & 0x02)
            readCbp(r, self);
        else
            setWord(self, 0x314, 0);
        bitSpill(r, self);
        flags = wordAt(self, 0x310);
        if (flags & 1) {
            callSelf(self, 0x29C);
            callSelf(self, 0x2A4);
        } else {
            if (wordAt(self, 0x314) != 0) callSelf(self, 0x2A0);
            callSelf(self, 0x2B0);
            setWord(self, 0x318, 0x400);
            setWord(self, 0x320, 0x400);
            setWord(self, 0x31C, 0x400);
        }
        tickCounter(self);
        bitFill(r, self);
        maybeRefill(self, stream, r);
        first = 0;
    }
    return endSlice(self, stream, r);
}
