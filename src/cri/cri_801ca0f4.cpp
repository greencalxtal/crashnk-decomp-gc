// CRI MPS/GC image-conversion kernels (.text 0x801CA0F4..0x801CB2DC), in
// the CRI middleware block that follows the bitstream/Huffman decoders
// fn_801C1CBC/fn_801C5EEC (docs/CENSUS.md). Flags: cflags_engine in
// configure.py (GC/2.7).
//
// All four kernels take the same context struct:
//   +0x18  destination block pointer
//   +0x20  source row stride, in bytes
//   +0x24  first source pointer
//   +0x28  second source pointer (fn_801CA0F4/fn_801CA790 only)
// Each processes 16 source rows of 16 bytes. The destination bytes of a
// row are scattered by the retail loops as two 8-byte halves: the first
// half at dst + row*8 (plus 0x80 after every eighth row) and the second
// half 0x40 bytes later, i.e. dst[(t/8)*0x80 + (t%8)*8] and
// dst[(t/8)*0x80 + (t%8)*8 + 0x40]. Retail dispatches on the source
// address alignment (src&3, or src&7 for the copy) only to pick load
// widths; the byte semantics are identical in every case, and the SWAR
// averaging idiom ((a&b) + (((a^b)&0xFEFEFEFE)>>1) + ((a^b)&0x01010101)
// per word) is the rounded average (a+b+1)>>1 per byte. The retail dcbt
// prefetches have no semantic effect and are omitted. All access is
// byte-wise, so nothing here depends on the GameCube byte order.

struct FourWords {
    int w[4];
};

extern "C" {
extern FourWords lbl_801EBC48;
}

static inline int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static inline void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static inline unsigned char* ptrAt(void* base, int off) {
    return *(unsigned char**)((char*)base + off);
}

// Destination half-row for row t's first 8 output bytes (see header).
static inline unsigned char* dstRow(unsigned char* dst, int t) {
    return dst + (t >> 3) * 0x80 + (t & 7) * 8;
}

// Retail fn_801CA0F4: rounded average of the 2x2 neighbourhood formed by
// rows a/b and neighbouring bytes: out[k] =
// (a[k] + a[k+1] + b[k] + b[k+1] + 2) >> 2. The retail kernel loads the
// 17 bytes of each input row (k+1 reaches byte 16) and packs four such
// averages per word with rlwinm/rlwimi.
extern "C" void fn_801CA0F4(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* srcA = ptrAt(ctx, 0x24);
    unsigned char* srcB = ptrAt(ctx, 0x28);
    int t, k;
    for (t = 0; t < 16; t++) {
        unsigned char* d = dstRow(dst, t);
        unsigned char* a = srcA + t * stride;
        unsigned char* b = srcB + t * stride;
        for (k = 0; k < 16; k++) {
            int v = (a[k] + a[k + 1] + b[k] + b[k + 1] + 2) >> 2;
            if (k < 8) {
                d[k] = (unsigned char)v;
            } else {
                d[0x40 + k - 8] = (unsigned char)v;
            }
        }
    }
}

// Retail fn_801CA320: rounded horizontal neighbour average of the single
// source: out[k] = (s[k] + s[k+1] + 1) >> 1, reading 17 bytes per row.
// The alignment switch only changes which unaligned words the kernel
// builds to feed the SWAR average.
extern "C" void fn_801CA320(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* src = ptrAt(ctx, 0x24);
    int t, k;
    for (t = 0; t < 16; t++) {
        unsigned char* d = dstRow(dst, t);
        unsigned char* s = src + t * stride;
        for (k = 0; k < 16; k++) {
            int v = (s[k] + s[k + 1] + 1) >> 1;
            if (k < 8) {
                d[k] = (unsigned char)v;
            } else {
                d[0x40 + k - 8] = (unsigned char)v;
            }
        }
    }
}

// Retail fn_801CA790: rounded average of the two sources byte by byte:
// out[k] = (a[k] + b[k] + 1) >> 1. Same destination scatter and the same
// alignment-only dispatch as fn_801CA320.
extern "C" void fn_801CA790(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* srcA = ptrAt(ctx, 0x24);
    unsigned char* srcB = ptrAt(ctx, 0x28);
    int t, k;
    for (t = 0; t < 16; t++) {
        unsigned char* d = dstRow(dst, t);
        unsigned char* a = srcA + t * stride;
        unsigned char* b = srcB + t * stride;
        for (k = 0; k < 16; k++) {
            int v = (a[k] + b[k] + 1) >> 1;
            if (k < 8) {
                d[k] = (unsigned char)v;
            } else {
                d[0x40 + k - 8] = (unsigned char)v;
            }
        }
    }
}

// Retail fn_801CAC50: plain 16x16 byte copy under the same destination
// scatter, dispatched on src&7 through jumptable_8022E498. The aligned
// cases also mask the effective stride down (case 0: &~7, case 4: &~3,
// cases 2/6: &~1, odd cases unmasked); that masking is part of the
// retail behaviour and is preserved here.
extern "C" void fn_801CAC50(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* src = ptrAt(ctx, 0x24);
    int effStride = stride;
    int t, k;
    switch ((int)src & 7) {
    case 0:
        effStride = stride & ~7;
        break;
    case 4:
        effStride = stride & ~3;
        break;
    case 2:
    case 6:
        effStride = stride & ~1;
        break;
    default:
        break;
    }
    for (t = 0; t < 16; t++) {
        unsigned char* d = dstRow(dst, t);
        unsigned char* s = src + t * effStride;
        for (k = 0; k < 16; k++) {
            if (k < 8) {
                d[k] = s[k];
            } else {
                d[0x40 + k - 8] = s[k];
            }
        }
    }
}

// Retail fn_801CB2B0: copies the four words at lbl_801EBC48 (all zero in
// the retail .rodata) into the context at +0x34..+0x43.
extern "C" void fn_801CB2B0(void* ctx) {
    FourWords* src = &lbl_801EBC48;
    int w0 = src->w[0];
    int w1 = src->w[1];
    setWord(ctx, 0x34, w0);
    int w2 = src->w[2];
    setWord(ctx, 0x38, w1);
    int w3 = src->w[3];
    setWord(ctx, 0x3C, w2);
    setWord(ctx, 0x40, w3);
}
