// cri unit .text 0x8019927C-0x8019A1EC: decode handle lifecycle and the WAV sample converters.

#include "include/cri_adxd.h"

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
void* memset(void*, int, unsigned long);
int memcmp(const void* a, const void* b, unsigned long n);
void fn_8019CDEC(void* arg0);
void* fn_8019CE40(int arg0, int arg1, int arg2, int arg3);
void fn_8019C65C(void* arg0, int arg1, int arg2);
void fn_8019D054(void);
void fn_8019D7C8(void);
void fn_8019D7E8(void);
int fn_801AA70C(Sj* sj);
int fn_801AA714(Sj* sj);
int fn_801AA71C(Sj* sj);
int fn_801A5348(void* dec);
short* fn_80198EB0(Adxd* h, int* offset, int* room, int* untilTrap);
int fn_8019A1EC(const void* data, int len, short* hdrSize, void* p6, void* p7, void* p8, void* p9, void* p10,
                void* p11, void* p12, void* p13);
void fn_80199680(Adxb* p);
void fn_80199A30(Adxb* p);
void fn_80199DD4(Adxb* p);

extern Adxd lbl_8025FFB8[16];
extern const char lbl_801E8760[]; // "RIFF"
extern const char lbl_801E8768[]; // "WAVE"

void fn_8019927C(Adxd* h) {
    if (h != 0) {
        Adxb* adx = h->adx;
        if (adx != 0) {
            h->adx = 0;
            fn_8019CDEC(adx);
        }
        fn_8019D7E8();
        memset(h, 0, sizeof(Adxd));
        fn_8019D7C8();
    }
}
}

static inline void reset(Adxd* h) {
    h->hdrLen = 0;
    h->nsmpl = 0;
    h->nbyte = 0;
    h->pos = 0;
    h->limit = 0x7FFFFFFF;
    h->trapPos = -1;
    h->trapCnt = 0;
    h->trapByte = 0;
    h->aiff = 0;
}

extern "C" {
Adxd* fn_801992D8(Sj* sji, int maxch, Sj** sjo) {
    Sj* out = sjo[0];
    int i;
    for (i = 0; i < 16; i++) {
        if (lbl_8025FFB8[i].used == 0) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    Adxd* h = &lbl_8025FFB8[i];
    int buf = fn_801AA71C(out);
    int size = fn_801AA714(out) / 2;
    int extra = fn_801AA70C(out) / 2;
    h->adx = (Adxb*)fn_8019CE40(maxch, buf, size, size + extra);
    if (h->adx == 0) {
        return 0;
    }
    fn_8019C65C(h->adx, (int)fn_80198EB0, (int)h);
    h->sji = sji;
    h->maxch = maxch;
    for (int j = 0; j < maxch; j++) {
        h->sjo[j] = sjo[j];
    }
    h->stat = 0;
    reset(h);
    h->trap = 0;
    h->trapCtx = 0;
    h->filter = 0;
    h->filterCtx = 0;
    h->used = 1;
    return h;
}

void fn_80199568(void) {
    memset(lbl_8025FFB8, 0, sizeof(lbl_8025FFB8));
}

void fn_80199598(void) {
    fn_8019D054();
    memset(lbl_8025FFB8, 0, sizeof(lbl_8025FFB8));
}

// 0x9A: sample layout of the raw stream (2 and 0: 16-bit, 1: unsigned 8-bit).
void fn_801995CC(Adxb* p) {
    if (p->pad9A == 2) {
        fn_80199680(p);
    } else if (p->pad9A == 1) {
        fn_80199A30(p);
    } else if (p->pad9A == 0) {
        fn_80199DD4(p);
    }
}

int fn_80199618(const char* data) {
    if (memcmp(data, lbl_801E8760, 4) == 0 && memcmp(data + 8, lbl_801E8768, 4) == 0) {
        return 1;
    }
    return 0;
}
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

extern "C" {
void fn_80199680(Adxb* p) {
    const unsigned char* src = (const unsigned char*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                dst[i] = src[i * 4] | (src[i * 4 + 2] << 8);
                dst2[i] = src[i * 4 + 1] | (src[i * 4 + 3] << 8);
            }
        } else {
            for (int i = 0; i < n; i++) {
                dst[i] = src[i * 2] | (src[i * 2 + 1] << 8);
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

void fn_80199A30(Adxb* p) {
    const unsigned char* src = (const unsigned char*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                dst[i] = (unsigned char)(src[i * 2] - 0x80) << 8;
                dst2[i] = (unsigned char)(src[i * 2 + 1] - 0x80) << 8;
            }
        } else {
            for (int i = 0; i < n; i++) {
                dst[i] = (unsigned char)(src[i] - 0x80) << 8;
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

// Little-endian 16-bit source.
#ifdef PORT
#define PUT_LE(dst, i, src, j) \
    ((dst)[i] = (short)(((const unsigned char*)(src))[(j)*2] | (((const unsigned char*)(src))[(j)*2 + 1] << 8)))
#else
#define PUT_LE(dst, i, src, j) __sthbrx((src)[j], (dst) + (i), 0)
#endif

void fn_80199DD4(Adxb* p) {
    const unsigned short* src = (const unsigned short*)p->src;
    if (p->state == 1 && fn_801A5348(p->dec) == 0) {
        int n = request(p);
        short* dst = p->x5C + p->x68;
        if (p->ch == 2) {
            short* dst2 = p->x5C + (p->x64 + p->x68);
            for (int i = 0; i < n; i++) {
                PUT_LE(dst, i, src, i * 2);
                PUT_LE(dst2, i, src, i * 2 + 1);
            }
        } else {
            for (int i = 0; i < n; i++) {
                PUT_LE(dst, i, src, i);
            }
        }
        decoded(p, n);
    }
    deliver(p);
}

// WAV/raw header parse into the decoder object; returns the header size.
short fn_8019A100(Adxb* p, const void* data, int len) {
    short hdrSize;
    p->x2 = 1;
    if (fn_8019A1EC(data, len, &hdrSize, &p->type, &p->bits, &p->blk, &p->ch, &p->rate, &p->total, &p->spb,
                    &p->pad9A) < 0) {
        return 0;
    }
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
    p->fmt = 1;
    return hdrSize;
}
}
