// cri unit .text 0x8019A1EC-0x8019BF2C: WAV, AIFF and AU header parsers and their sample converters.

#include "include/cri_adxb.h"

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
int memcmp(const void* a, const void* b, unsigned long n);
int fn_801A5348(void* dec);
void fn_8019A510(Adxb* p);
void fn_8019A848(Adxb* p);
void fn_8019B098(Adxb* p);
void fn_8019B45C(Adxb* p);
void fn_8019B794(Adxb* p);
const unsigned char* fn_8019ADE4(const unsigned char* data, int* rate, int* ch, int* bits, int* total);
const unsigned char* fn_8019BD24(const unsigned char* data, int len, int* rate, int* ch, int* bits, int* total,
                                 int* fmt);

extern void (*lbl_80260978)(Adxb*);
extern void (*lbl_8026097C)(void*, void*);
extern const char* lbl_8022D208; // "fmt "
extern const char* lbl_8022D20C; // "data"
extern short lbl_8022D210[256];  // 8-bit code to PCM
extern const char lbl_801E8770[]; // "FORM"
extern const char lbl_801E8778[]; // "AIFF"
extern const char lbl_801E8780[]; // ".snd"
extern const char lbl_801E8788[]; // ".sd"
}

static inline int le16(const unsigned char* p) {
    return p[0] | (p[1] << 8);
}
static inline int be16(const unsigned char* p) {
    return p[1] | (p[0] << 8);
}
static inline unsigned int le32(const unsigned char* p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned int)p[3] << 24);
}
static inline unsigned int be32(const unsigned char* p) {
    return p[3] | (p[2] << 8) | (p[1] << 16) | ((unsigned int)p[0] << 24);
}

// Offset of a 4-byte chunk id, searched byte by byte; len when absent.
static inline int findChunk(const unsigned char* data, int len, const char** id) {
    int i;
    for (i = 0; i < len; i++) {
        if (memcmp(data + i, *id, 4) == 0) {
            break;
        }
    }
    return i;
}

// Ask for output room and clamp the frame count to it.
static inline int request(Adxb* p) {
    p->cb1(p->cb1Arg, &p->x68, &p->x6C, &p->x70);
    int n = p->x60 - p->x68;
    if (n > p->x6C) {
        n = p->x6C;
    }
    if (n > p->x4C) {
        n = p->x4C;
    }
    return n;
}

static inline void decoded(Adxb* p, int n) {
    p->x90 = n;
    p->x94 = p->ch * (n * 2);
    p->state = 2;
}

static inline void deliver(Adxb* p) {
    if (p->state == 2) {
        p->cb2(p->cb2Arg, p->x94, p->x90);
        p->state = 3;
    }
}

// Signed 8-bit source.
static inline void convert8(Adxb* p) {
    const unsigned char* src = (const unsigned char*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                dst[i] = src[i * 2] << 8;
                dst2[i] = src[i * 2 + 1] << 8;
            }
        } else {
            for (int i = 0; i < n; i++) {
                dst[i] = src[i] << 8;
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

// Little-endian 16-bit source.
#ifdef PORT
#define GET_LE(src, j) ((short)le16((const unsigned char*)((src) + (j))))
#else
#define GET_LE(src, j) (((src)[j] >> 8) | ((src)[j] << 8))
#endif

static inline void convert16(Adxb* p) {
    const unsigned short* src = (const unsigned short*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                dst[i] = GET_LE(src, i * 2);
                dst2[i] = GET_LE(src, i * 2 + 1);
            }
        } else {
            for (int i = 0; i < n; i++) {
                dst[i] = GET_LE(src, i);
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

static inline void reset(Adxb* p) {
    p->x1C = 0;
    p->x26 = 0;
    p->x24 = 0;
    p->x34 = 0;
    p->x30 = 0;
    p->x2C = 0;
    p->x28 = 0;
    p->x20 = 0;
    p->x50 = p->ch;
    p->x54 = p->blk;
    p->x58 = p->spb;
    p->x5C = p->x3C;
    p->x60 = p->x40;
    p->x64 = p->x44;
    p->x8C = 0;
    p->x88 = 0;
}

static inline void setFormat(Adxb* p, int rate, int ch, int bits, int total) {
    p->rate = rate;
    p->ch = ch;
    p->bits = bits;
    p->total = total;
    p->type = -1;
    p->blk = p->ch * p->bits / 8;
    p->spb = 1;
}

extern "C" {
// WAV header; returns 0, or -1 when the stream cannot be played.
int fn_8019A1EC(const unsigned char* data, int len, short* hdrSize, signed char* type, signed char* bits,
                signed char* blk, signed char* ch, int* rate, int* total, int* spb, short* fmt) {
    int i = findChunk(data, len, &lbl_8022D208);
    if (i == len || i % 4 != 0) {
        return -1;
    }
    const unsigned char* f = data + i;
    if ((short)le16(f + 8) > 1) {
        return -1;
    }
    int j = findChunk(data, len, &lbl_8022D20C);
    if (j == len) {
        return -1;
    }
    int size = le32(data + j + 4);
    *hdrSize = j + 8;
    *type = -1;
    *rate = le32(f + 0xC);
    *ch = le16(f + 0xA);
    *bits = le16(f + 0x16);
    *blk = le16(f + 0x14);
    *total = size / *blk;
    *spb = 1;
    if (*bits == 16) {
        *fmt = 0;
    } else if (*bits == 8) {
        *fmt = 1;
    } else if (*bits == 4) {
        *blk = *ch * 2;
        *spb = 4;
        *total = size / 2 / *ch;
        *bits = 16;
        *fmt = 2;
    }
    if (*bits == 0) {
        return -1;
    }
    if (*blk == 0) {
        return -1;
    }
    if (*ch <= 0 || *ch > 2) {
        return -1;
    }
    return *rate == 0 ? -1 : 0;
}

void fn_8019A454(Adxb* p) {
    lbl_80260978(p);
}

void fn_8019A480(Adxb* p, int v) {
    p->padB4[0] = v;
    p->padB4[1] = v / 96;
}

void fn_8019A4A4(Adxb* p, void* sj) {
    if ((void*)p->xB0 != 0) {
        lbl_8026097C((void*)p->xB0, sj);
    }
}

void fn_8019A4DC(Adxb* p) {
    if (p->pad9A == 1) {
        fn_8019A510(p);
    } else {
        fn_8019A848(p);
    }
}

void fn_8019A510(Adxb* p) {
    convert8(p);
}

void fn_8019A848(Adxb* p) {
    convert16(p);
}

int fn_8019ABF8(Adxb* p, const unsigned char* data, int len) {
    int rate, ch, bits, total;
    short hdrSize;
    int err;
    p->x2 = 1;
    if (len < 0x1000) {
        hdrSize = 0;
        err = -1;
    } else {
        const unsigned char* pcm = fn_8019ADE4(data, &rate, &ch, &bits, &total);
        if (pcm == 0) {
            err = -1;
        } else {
            hdrSize = pcm - data;
            if (hdrSize <= 0) {
                err = -1;
            } else {
                setFormat(p, rate, ch, bits, total);
                err = 0;
            }
        }
    }
    if (err < 0) {
        return 0;
    }
    reset(p);
    p->fmt = 3;
    if (p->bits == 8) {
        p->pad9A = 1;
    } else {
        p->pad9A = 0;
    }
    return hdrSize;
}

int fn_8019AD7C(const char* data) {
    if (memcmp(data, lbl_801E8770, 4) == 0 && memcmp(data + 8, lbl_801E8778, 4) == 0) {
        return 1;
    }
    return 0;
}

// AIFF header; returns the start of the sample data, or 0.
const unsigned char* fn_8019ADE4(const unsigned char* data, int* rate, int* ch, int* bits, int* total) {
    const unsigned char* result = 0;
    int haveComm = 0;
    int haveSsnd = 0;
    if (le32(data) != 0x4D524F46) { // "FORM"
        return 0;
    }
    if (le32(data + 8) != 0x46464941) { // "AIFF"
        return 0;
    }
    const unsigned char* c = data + 0xC;
    const unsigned char* end = c + (be32(data + 4) - 4);
    while (c < end) {
        int id = le32(c);
        int size = be32(c + 4);
        c += 8;
        if (id == 0x4D4D4F43) { // "COMM"
            if (haveComm) {
                continue;
            }
            if (size < 0x12) {
                return 0;
            }
            haveComm = 1;
            *ch = be16(c);
            *total = be32(c + 2);
            *bits = be16(c + 6);
            // Sample rate is an 80-bit float; only the top 16 mantissa bits are used (sraw shift rule).
            int shift = (0x400E - be16(c + 8)) & 63;
            *rate = shift < 32 ? be16(c + 10) >> shift : 0;
            c += 0x12;
            if (haveSsnd) {
                break;
            }
        } else if (id == 0x444E5353) { // "SSND"
            if (haveSsnd) {
                continue;
            }
            unsigned int offset = be32(c);
            c += 4;
            haveSsnd = 1;
            result = c + offset;
            if (haveComm) {
                break;
            }
        } else {
            c += (size + 1) & ~1;
        }
    }
    return result;
}

void fn_8019B054(Adxb* p) {
    if (p->pad9A == 2) {
        fn_8019B098(p);
    } else if (p->pad9A == 1) {
        fn_8019B45C(p);
    } else {
        fn_8019B794(p);
    }
}

// 8-bit codes expanded through a table.
void fn_8019B098(Adxb* p) {
    const unsigned char* src = (const unsigned char*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                dst[i] = lbl_8022D210[src[i * 2]];
                dst2[i] = lbl_8022D210[src[i * 2 + 1]];
            }
        } else {
            for (int i = 0; i < n; i++) {
                dst[i] = lbl_8022D210[src[i]];
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

void fn_8019B45C(Adxb* p) {
    convert8(p);
}

void fn_8019B794(Adxb* p) {
    convert16(p);
}

int fn_8019BB44(Adxb* p, const unsigned char* data, int len) {
    int rate, ch, bits, total, fmt;
    short hdrSize;
    int err;
    p->x2 = 1;
    if (len < 8) {
        hdrSize = 0;
        err = -1;
    } else {
        const unsigned char* pcm = fn_8019BD24(data, len, &rate, &ch, &bits, &total, &fmt);
        if (pcm == 0) {
            err = -1;
        } else {
            hdrSize = pcm - data;
            if (hdrSize <= 0) {
                err = -1;
            } else {
                setFormat(p, rate, ch, bits, total);
                err = 0;
            }
        }
    }
    if (err < 0) {
        return 0;
    }
    reset(p);
    p->fmt = 4;
    p->pad9A = fmt;
    return hdrSize;
}

int fn_8019BCBC(const char* data) {
    if (memcmp(data, lbl_801E8780, 4) == 0 || memcmp(data, lbl_801E8788, 4) == 0) {
        return 1;
    }
    return 0;
}

// AU header; returns the start of the sample data, or 0.
const unsigned char* fn_8019BD24(const unsigned char* data, int len, int* rate, int* ch, int* bits, int* total,
                                 int* fmt) {
    unsigned int magic = le32(data);
    if (magic != 0x0064732E && magic != 0x646E732E) { // ".sd", ".snd"
        return 0;
    }
    int offset = be32(data + 4);
    if (offset > len) {
        return 0;
    }
    int size = be32(data + 8);
    switch ((int)be32(data + 0xC)) {
    case 1:
        *fmt = 2;
        *bits = 8;
        break;
    case 2:
        *fmt = 1;
        *bits = 8;
        break;
    case 3:
        *fmt = 0;
        *bits = 16;
        break;
    default:
        return 0;
    }
    *rate = be32(data + 0x10);
    *ch = be32(data + 0x14);
    if (*fmt == 2) {
        *total = size / *ch;
    } else if (*fmt == 1) {
        *total = size / *ch;
    } else if (*fmt == 0) {
        *total = size / 2 / *ch;
    } else {
        *total = 0x7FFFFFFF;
    }
    return data + offset;
}
}
