// CRI MPS/GC MPEG-1 decoder (.text 0x801B2968..0x801B34B8): macroblock offset
// helpers, the skipped-macroblock copy of forward pictures and the
// bidirectional residual pass. Surrounding range: CRI middleware
// (docs/CENSUS.md). Flags: cflags_engine in configure.py (GC/2.7).
//
// `self` is the big CRI decoder context, reached by fixed byte offsets (same
// convention as cri_801b34b8.cpp). A plane geometry block ("geom") holds three
// plane pointers (Y left, Y right, chroma) and the two s16 strides at
// +0xC/+0xE; `ofs` is the {luma, chroma} byte offset pair of a macroblock.

#ifndef PORT  // the host declares both
struct div_t {
    int quot, rem;
};
extern "C" div_t div(int, int);
#endif

static inline int wordAt(const void* b, int off) {
    return *(const int*)((const char*)b + off);
}
static inline void setWord(void* b, int off, int v) {
    *(int*)((char*)b + off) = v;
}
static inline short halfAt(const void* b, int off) {
    return *(const short*)((const char*)b + off);
}
typedef void (*CriHookFn)(void*);

struct Geometry {
    char* y0;
    char* y1;
    char* c;
    short stride, cstride;
};

// One 8x8 pixel block, moved as eight doubles.
struct Block {
    double row[8];
};

struct Macroblock {
    Block b[6];
};

// The part of the decoder context used by fn_801B2AB4.
struct Ctx {
    char pad0[0xE0];
    char* dst; // block copy state: destination, source stride, source
    int unkE4;
    int stride;
    int unkEC;
    char* src;
    char padF4[0x234 - 0xF4];
    Geometry ref;
    Geometry out;
    Macroblock* buf;
    char pad258[0x290 - 0x258];
    void (*mbOffset)(void* self, int mb, int* ofs, const void* geom);
    char pad294[0x308 - 0x294];
    int mb;
    char pad30C[0xCC0 - 0x30C];
    Block blocks[6];
};

static inline void loadBlock(const Ctx* c, Block* w) {
    int stride = c->stride & ~7;
    const char* s = c->src;
    w->row[0] = *(const double*)s; s += stride;
    w->row[1] = *(const double*)s; s += stride;
    w->row[2] = *(const double*)s; s += stride;
    w->row[3] = *(const double*)s; s += stride;
    w->row[4] = *(const double*)s; s += stride;
    w->row[5] = *(const double*)s; s += stride;
    w->row[6] = *(const double*)s; s += stride;
    w->row[7] = *(const double*)s;
}

static inline char* storeBlock(const Ctx* c, const Block* w) {
    double* d = (double*)c->dst;
    d[0] = w->row[0];
    d[1] = w->row[1];
    d[2] = w->row[2];
    d[3] = w->row[3];
    d[4] = w->row[4];
    d[5] = w->row[5];
    d[6] = w->row[6];
    d[7] = w->row[7];
    return (char*)(d + 8);
}

extern "C" void fn_801B2FCC(void* blocks, void* ofs, void* geom);

// Retail fn_801B2968: byte offsets of macroblock `mb` from its row and column.
extern "C" void fn_801B2968(void* self, int mb, int* out, const void* geom) {
    div_t q = div(mb, wordAt(self, 0x1D8));
    int cstride = ((const Geometry*)geom)->cstride;
    out[0] = q.rem * 8 + q.quot * 8 * ((const Geometry*)geom)->stride;
    out[1] = q.rem * 16 + q.quot * 16 * cstride;
}

// Retail fn_801B29E4: the same from the {row, column} byte table at +0x1344.
extern "C" void fn_801B29E4(void* self, int mb, int* out, const void* geom) {
    const unsigned char* pair = (const unsigned char*)self + mb * 2 + 0x1344;
    int row = pair[0];
    int col = pair[1];
    int stride = ((const Geometry*)geom)->stride;
    int cstride = ((const Geometry*)geom)->cstride;
    out[0] = (signed char)col * 8 + (signed char)row * 8 * stride;
    out[1] = (signed char)col * 16 + (signed char)row * 16 * cstride;
}

// Retail fn_801B2A34: run the hook at +0x2A8 on each skipped macroblock.
extern "C" void fn_801B2A34(void* self, int limit) {
    int end = wordAt(self, 0x308);
    int cur;
    CriHookFn hook;
    setWord(self, 0x314, 0);
    cur = end - limit + 1;
    hook = (CriHookFn)(void*)wordAt(self, 0x2A8);
    while (cur < end) {
        setWord(self, 0x308, cur);
        hook(self);
        cur++;
    }
    setWord(self, 0x308, end);
}

// Retail fn_801B2AB4: skipped macroblocks of a forward picture. Copies each
// one from the reference planes (+0x234) to the output buffer (+0x254) and,
// through the work blocks at +0xCC0, to the planes at +0x244.
extern "C" void fn_801B2AB4(Ctx* c, int count) {
    Block* w = c->blocks;
    Geometry* geom = &c->ref;
    Geometry* out = geom + 1;
    int stride = c->ref.stride;
    int cstride = c->ref.cstride;
    Macroblock* buf = c->buf;
    int ofs[2];

    c->buf = &buf[count - 1];
    while (--count != 0) {
        c->mbOffset(c, c->mb - count, ofs, geom);
        c->stride = stride;
        c->dst = (char*)buf;
        c->src = geom->y0 + ofs[0];
        loadBlock(c, &w[0]);
        c->dst = storeBlock(c, &w[0]);
        c->src = geom->y1 + ofs[0];
        loadBlock(c, &w[1]);
        c->dst = storeBlock(c, &w[1]);
        c->stride = cstride;
        c->src = geom->c + ofs[1];
        loadBlock(c, &w[2]);
        c->dst = storeBlock(c, &w[2]);
        c->src += 8;
        loadBlock(c, &w[3]);
        c->dst = storeBlock(c, &w[3]);
        c->src += (cstride - 1) * 8;
        loadBlock(c, &w[4]);
        c->dst = storeBlock(c, &w[4]);
        c->src += 8;
        loadBlock(c, &w[5]);
        buf = (Macroblock*)storeBlock(c, &w[5]);
        w = c->blocks;
        fn_801B2FCC(w, ofs, out);
    }
}

// Retail fn_801B2FCC: write the six 8x8 blocks of a macroblock to the planes
// of `geom`: two luma blocks, then the 16x16 chroma tile (blocks 2/3 above 4/5).
extern "C" void fn_801B2FCC(void* blocks, void* ofs, void* geom) {
    const Block* w = (const Block*)blocks;
    int stride = halfAt(geom, 0xC) & ~7;
    int cstride;
    char *d, *e;

#define PUT(p, v, step) *(double*)(p) = (v); (p) += (step)
#define PUT2(b, i)                    \
    PUT(d, w[b].row[i], cstride);     \
    PUT(e, w[(b) + 1].row[i], cstride)
    d = (char*)(wordAt(geom, 0) + wordAt(ofs, 0));
    PUT(d, w[0].row[0], stride);
    PUT(d, w[0].row[1], stride);
    PUT(d, w[0].row[2], stride);
    PUT(d, w[0].row[3], stride);
    PUT(d, w[0].row[4], stride);
    PUT(d, w[0].row[5], stride);
    PUT(d, w[0].row[6], stride);
    *(double*)d = w[0].row[7];
    d = (char*)(wordAt(geom, 4) + wordAt(ofs, 0));
    PUT(d, w[1].row[0], stride);
    PUT(d, w[1].row[1], stride);
    PUT(d, w[1].row[2], stride);
    PUT(d, w[1].row[3], stride);
    PUT(d, w[1].row[4], stride);
    PUT(d, w[1].row[5], stride);
    PUT(d, w[1].row[6], stride);
    *(double*)d = w[1].row[7];
    cstride = halfAt(geom, 0xE) & ~7;
    d = (char*)(wordAt(geom, 8) + wordAt(ofs, 4));
    e = d + 8;
    PUT2(2, 0); PUT2(2, 1); PUT2(2, 2); PUT2(2, 3);
    PUT2(2, 4); PUT2(2, 5); PUT2(2, 6); PUT2(2, 7);
    PUT2(4, 0); PUT2(4, 1); PUT2(4, 2); PUT2(4, 3);
    PUT2(4, 4); PUT2(4, 5); PUT2(4, 6);
    *(double*)d = w[4].row[7];
    *(double*)e = w[5].row[7];
#undef PUT2
#undef PUT
}

// Retail fn_801B3230: average the forward and backward predictions of six 8x8
// blocks (in place), add the residual through the clip table when the top bit
// of the shifting coded mask is set, and copy each block to dst.
// blk: clip table, s16 residual, forward and backward prediction.
extern "C" void fn_801B3230(void* dst, void* blk, int mask) {
    unsigned char *a, *b;
    short* res;
    unsigned char* clip;
    double* d = (double*)dst;
    int i, k;

    res = ((short**)blk)[1];
    a = ((unsigned char**)blk)[2];
    b = ((unsigned char**)blk)[3];
    clip = ((unsigned char**)blk)[0];

#define AVG(n) ((a[n] + b[n] + 1) >> 1)
    for (i = 0; i < 6; i++) {
        if (mask >= 0) {
            res += 64;
            for (k = 0; k < 8; k++) {
                a[0] = AVG(0);
                a[1] = AVG(1);
                a[2] = AVG(2);
                a[3] = AVG(3);
                a[4] = AVG(4);
                a[5] = AVG(5);
                a[6] = AVG(6);
                a[7] = AVG(7);
                a += 8;
                b += 8;
            }
        } else {
            for (k = 0; k < 8; k++) {
                a[0] = clip[res[0] + AVG(0)];
                a[1] = clip[res[1] + AVG(1)];
                a[2] = clip[res[2] + AVG(2)];
                a[3] = clip[res[3] + AVG(3)];
                a[4] = clip[res[4] + AVG(4)];
                a[5] = clip[res[5] + AVG(5)];
                a[6] = clip[res[6] + AVG(6)];
                a[7] = clip[res[7] + AVG(7)];
                a += 8;
                b += 8;
                res += 8;
            }
        }
        d[0] = ((double*)a)[-8];
        d[1] = ((double*)a)[-7];
        d[2] = ((double*)a)[-6];
        d[3] = ((double*)a)[-5];
        d[4] = ((double*)a)[-4];
        d[5] = ((double*)a)[-3];
        d[6] = ((double*)a)[-2];
        d[7] = ((double*)a)[-1];
        d += 8;
        mask <<= 1;
    }
#undef AVG
}
