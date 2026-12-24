// CRI ADX encoder: stream terminator, encode pump, frame writer and the
// per-channel ADPCM predictor/quantiser (.text 0x801A079C..0x801A15A4).
// Field offsets are read from the retail asm.

struct Ck {
    unsigned char* data;
    int len;
};

// vtable slot at byte offset off of object o
#define VT(o, off) (*(void***)(o))[(off) / 4]
#define SJ_GET(sj, id, n, ck) ((void (*)(void*, int, int, Ck*))VT(sj, 0x18))(sj, id, n, ck)
#define SJ_UNGET(sj, id, ck) ((void (*)(void*, int, Ck*))VT(sj, 0x1C))(sj, id, ck)
#define SJ_PUT(sj, id, ck) ((void (*)(void*, int, Ck*))VT(sj, 0x20))(sj, id, ck)
#define SJ_NUM(sj, id) ((int (*)(void*, int))VT(sj, 0x24))(sj, id)

struct AdxPred {
    int x0;
    short c1, c2;  // +0x4, coefficients (Q12)
    short h1, h2;  // +0x8, history
};

struct AdxChEnc {
    int x0;
    short c1, c2;       // +0x04
    short h1, h2;       // +0x08
    int xC[2];
    int num;            // +0x14
    short res[32];      // +0x18
    signed char code[32];  // +0x58
    int peak;           // +0x78
    short scale;        // +0x7C
    double gain;        // +0x80
    AdxPred* pred;      // +0x88
};

struct AdxEnc {
    int x0;
    void* out[2];       // +0x04
    void* sj;           // +0x0C
    char x10[0x1C];
    int x2C;
    int pos;            // +0x30
    char x34[8];
    int total;          // +0x3C
    int x40;
    int nsmpl;          // +0x44 samples per block
    char x48[8];
    int size;           // +0x50
    int bits;           // +0x54
    int nch;            // +0x58
    char x5C[0x10];
    int x6C;
    char x70[0x10];
    AdxChEnc* ch[2];    // +0x80
    short h1[2];        // +0x88
    short h2[2];        // +0x8C
    short in[2][32];    // +0x90
    short smp[2][32];   // +0x110
    short nrm[2][32];   // +0x190
    short deq[2][32];   // +0x210
    short scale[2];     // +0x290
    int x294;
    double gain[2];     // +0x298
    unsigned char code[2][16];  // +0x2A8
    char x2C8[8];
    short key, mult, add;  // +0x2D0 encryption
};

extern "C" {
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
extern const double lbl_801E9070;
extern const double lbl_801E9078;  // 32767.0
extern int lbl_8022D410;           // largest scale

int fn_801A0C68(AdxEnc* e);
void fn_801A0EA8(AdxEnc* e, int ch);
int fn_801A10DC(AdxEnc* e, int ch);
}

static inline int clamp16(int v) {
    if (v < -0x8000) return -0x8000;
    if (v > 0x7FFF) return 0x7FFF;
    return v;
}

// nearest multiple of 0x1249, then the 4 bit range
static inline int quant(int v) {
    int q = v < 0 ? (v - 0x924) / 0x1249 : (v + 0x924) / 0x1249;
    if (q < -8) return -8;
    if (q > 7) return 7;
    return q;
}

// one step of the residual filter; the first sample of a block resets it
static inline void filter(AdxChEnc* c, int i, short x) {
    if (i == 0) {
        for (int k = 0; k < c->num; k++) c->res[k] = 0;
        c->peak = 0;
    }
    if (c) {
        short r = clamp16(x - ((c->c1 * c->h1) >> 12) - ((c->c2 * c->h2) >> 12));
        c->res[i] = r;
        int a = r < 0 ? -r : r;
        if (a > c->peak) c->peak = a;
        c->h2 = c->h1;
        c->h1 = x;
    }
}

// append the terminator block (0x8001, pad length, zeros)
extern "C" int fn_801A079C(AdxEnc* e) {
    void* sj = e->sj;
    int n;
    if (e->x6C > 0) {
        n = (e->x2C + e->size + 0x7FF) / 2048 * 2048 - e->x2C;
    } else {
        n = e->size;
    }
    int pad = n - 4;
    if (SJ_NUM(sj, 0) < n) return 0;

    Ck ck;
    SJ_GET(sj, 0, 2, &ck);
    if (ck.len < 2) {
        SJ_UNGET(sj, 0, &ck);
    } else {
        ck.data[0] = 0x80;
        ck.data[1] = 0x01;
        SJ_PUT(sj, 1, &ck);
    }
    SJ_GET(sj, 0, 2, &ck);
    if (ck.len < 2) {
        SJ_UNGET(sj, 0, &ck);
    } else {
        ck.data[0] = (unsigned char)(pad >> 8);
        ck.data[1] = (unsigned char)pad;
        SJ_PUT(sj, 1, &ck);
    }
    char zero = 0;
    for (int i = 0; i < (short)pad; i++) {
        Ck c;
        SJ_GET(sj, 0, 1, &c);
        if (c.len < 1) {
            SJ_UNGET(sj, 0, &c);
        } else {
            memcpy(c.data, &zero, 1);
            SJ_PUT(sj, 1, &c);
        }
    }
    return n;
}

// encode blocks while there is room downstream and samples to take
extern "C" int fn_801A09CC(AdxEnc* e) {
    int total = 0;
    void* sj = e->sj;
    do {
        if (SJ_NUM(sj, 0) / 18 / e->nch <= 0) break;
        int n = e->total - e->pos;
        short* buf[2];
        buf[0] = e->in[0];
        buf[1] = e->in[1];
        if (e->nsmpl < n) n = e->nsmpl;

        int got = 0;
        int ch;
        for (ch = 0; ch < e->nch; ch++) {
            got = (unsigned)SJ_NUM(e->out[ch], 1) >> 1;
            if (got < n) {
                got = 0;
                break;
            }
        }
        if (ch >= e->nch) {
            for (ch = 0; ch < e->nch; ch++) {
                got = 0;
                while (got < n) {
                    Ck ck;
                    SJ_GET(e->out[ch], 1, n * 2, &ck);
                    memcpy(buf[ch] + got, ck.data, ck.len);
                    got += (short)((unsigned)ck.len >> 1);
                    SJ_PUT(e->out[ch], 0, &ck);
                }
            }
        }
        if (got == 0) break;
        if (n < e->nsmpl) {
            for (ch = 0; ch < e->nch; ch++) {
                if (buf[ch]) memset(buf[ch] + n, 0, (e->nsmpl - n) * 2);
            }
        }
        e->pos += e->nsmpl;
        for (ch = 0; ch < e->nch; ch++) {
            fn_801A10DC(e, ch);
            AdxChEnc* c = e->ch[ch];
            e->scale[ch] = c->scale;
            e->gain[ch] = c->gain;
            e->h1[ch] = c->pred->h1;
            e->h2[ch] = c->pred->h2;
            fn_801A0EA8(e, ch);
        }
        if (e->nsmpl == 0) break;
        total += fn_801A0C68(e);
    } while (e->pos < e->total);
    return total;
}

// write one byte to the output joint
static inline void putByte(void* sj, unsigned char b) {
    Ck ck;
    SJ_GET(sj, 0, 1, &ck);
    if (ck.len < 1) {
        SJ_UNGET(sj, 0, &ck);
    } else {
        memcpy(ck.data, &b, 1);
        SJ_PUT(sj, 1, &ck);
    }
}

// write one 18 byte frame per channel: scale (encrypted), then 16 code bytes
extern "C" int fn_801A0C68(AdxEnc* e) {
    void* sj = e->sj;
    int written = 0;
    for (int ch = 0; ch < e->nch; ch++) {
        short key = e->key;
        int v = (short)(e->scale[ch] - 1) ^ key;
        e->key = (short)(key * e->mult + e->add);
        e->key = e->key & 0x7FFF;
        int any = 0;
        for (int i = 0; i < 16; i++) any |= e->code[ch][i];
        if (any == 0) v = 0;
        short s = v;
        putByte(sj, (unsigned char)(s >> 8));
        putByte(sj, (unsigned char)s);
        Ck ck;
        SJ_GET(sj, 0, 0x10, &ck);
        if (ck.len < 0x10) {
            SJ_UNGET(sj, 0, &ck);
        } else {
            memcpy(ck.data, e->code[ch], 0x10);
            SJ_PUT(sj, 1, &ck);
        }
        written += 18;
    }
    return written;
}

// quantise a block with the chosen scale and pack the codes
extern "C" void fn_801A0EA8(AdxEnc* e, int ch) {
    int per = 8 / e->bits;
    AdxChEnc* c = e->ch[ch];
    short* smp = e->smp[ch];
    short* nrm = e->nrm[ch];
    short* deq = e->deq[ch];
    unsigned char* p = e->code[ch] - 1;
    int pos = 0;
    for (int i = 0; i < e->nsmpl; i++) {
        smp[i] = c ? c->res[i] : 0;
        nrm[i] = clamp16((int)(c->gain * smp[i]));
        int q = quant(nrm[i]);
        deq[i] = clamp16((int)(c->gain * (q * c->scale)));
        if (i % per == 0) {
            pos = 1;
            *++p = 0;
        }
        int sh = 8 - e->bits;
        signed char code = (((q << sh) & 0xFF) >> sh) << (e->bits * (per - pos));
        pos++;
        *p |= code;
    }
}

// pick the block's scale from the filter residual, then run the closed loop
extern "C" int fn_801A10DC(AdxEnc* e, int ch) {
    short* in = e->in[ch];
    AdxChEnc* c = e->ch[ch];
    AdxPred* pred = c->pred;
    int i;

    c->h1 = e->h1[ch];
    c->h2 = e->h2[ch];
    for (i = 0; i < e->nsmpl; i++) filter(c, i, in[i]);

    int t = (c->peak - 1) / 7 + 1;
    int lim = lbl_8022D410;
    int scale;
    if ((t < lim ? t : lim) <= 1) {
        scale = 1;
    } else {
        scale = t < lim ? t : lim;
    }
    c->scale = scale;
    if (c->peak == 0) {
        c->gain = lbl_801E9078;
    } else {
        c->gain = lbl_801E9078 / (double)c->peak;
    }

    AdxPred* p = c->pred;
    p->h1 = e->h1[ch];
    p->h2 = e->h2[ch];
    for (i = 0; i < e->nsmpl; i++) {
        short x = in[i];
        c->h1 = pred->h1;
        c->h2 = pred->h2;
        filter(c, i, x);
        short r = c ? c->res[i] : 0;
        int q = quant(clamp16((int)(c->gain * r)));
        c->code[i] = q;
        short d = clamp16(q * c->scale);
        AdxPred* h = c->pred;
        if (h) {
            short h1 = h->h1;
            int y = clamp16(d + ((h->c1 * h1 + h->c2 * h->h2) >> 12));
            h->h2 = h1;
            h->h1 = y;
        }
    }
    return 0;
}
