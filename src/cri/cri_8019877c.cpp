// cri unit .text 0x8019877C-0x8019921C: ADX decode server, from the header to the PCM output.

#include "include/cri_adxd.h"

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
void* memcpy(void*, const void*, unsigned long);
void fn_801AB328(SjChunk* src, int n, SjChunk* dst, SjChunk* rest);
void fn_8019BF2C(Adxb* p);
int fn_8019C3AC(Adxb* p);
int fn_8019C3B4(Adxb* p);
void fn_8019C3BC(Adxb* p);
void fn_8019C404(Adxb* p);
void fn_8019C43C(Adxb* p);
void fn_8019C454(Adxb* p, const signed char* src, int size);
int fn_8019C4C4(Adxb* p);
int fn_8019C5BC(Adxb* p);
int fn_8019C5C4(Adxb* p);
int fn_8019C638(void* arg0);
short fn_8019C64C(void* arg0);
short* fn_8019C654(Adxb* p);
int fn_8019C668(Adxb* p, unsigned short* data, int len);
void fn_8019E508(const char* msg, const char* name);
int fn_801AA71C(Sj* sj);

extern Adxd lbl_8025FFB8[16];
extern const char lbl_801E8708[]; // "E03010901 ADXB_DecodeHeader: "
extern const char lbl_801E8728[]; // "Can not decode this file format."

void fn_80198CA8(Adxd* h);
void ADXB_DecodeHeader(Adxd* h);

void fn_8019877C(Adxd* h, int v) {
    h->trapByte = v;
}

void fn_80198784(Adxd* h, int v) {
    h->trapCnt = v;
}

void fn_8019878C(Adxd* h, int v) {
    h->trapPos = v;
}

void fn_80198794(Adxd* h, void (*trap)(void*), void* ctx) {
    h->trap = trap;
    h->trapCtx = ctx;
}

void fn_801987A0(Adxd* h, int v) {
    h->pos = v;
}

int fn_801987A8(Adxd* h) {
    return h->nsmpl;
}
}

// Hand the decoded block to the output joints.
static inline void flush(Adxd* h) {
    Adxb* adx = h->adx;
    Sj* sji = h->sji;
    int total = fn_8019C5BC(adx);
    int nbyte = fn_8019C3B4(adx);
    int n = fn_8019C3AC(adx);
    int ns = total - h->pos;
    SjChunk ck;
    SjChunk rest;
    if (n < ns) {
        ns = n;
    }
    fn_801AB328(&h->ckIn, nbyte, &ck, &rest);
    sji->put(0, &ck);
    sji->unget(1, &rest);
    for (int i = 0; i < fn_8019C638(h->adx); i++) {
        fn_801AB328(&h->ckOut[i], ns * 2, &ck, &rest);
        if (h->filter != 0) {
            h->filter(h->filterCtx, i, ck.data, ck.len);
        }
        h->sjo[i]->put(1, &ck);
        h->sjo[i]->unget(0, &rest);
    }
    h->nsmpl += ns;
    h->nbyte += nbyte;
    h->pos += ns;
    h->trapCnt += ns;
    h->trapByte += nbyte;
    fn_8019C3BC(adx);
}

static inline void skip(Adxd* h) {
    Adxb* adx = h->adx;
    int total = fn_8019C5BC(adx);
    int nbyte = fn_8019C3B4(adx);
    int n = fn_8019C3AC(adx);
    int ns = total - h->pos;
    if (n < ns) {
        ns = n;
    }
    h->nsmpl += ns;
    h->nbyte += nbyte;
    h->pos += ns;
}

static inline void exec(Adxd* h) {
    if (h->stat == 2) {
        Adxb* adx = h->adx;
        if (fn_8019C4C4(adx) == 0) {
            fn_80198CA8(h);
        }
        fn_8019BF2C(adx);
        if (fn_8019C4C4(adx) == 3) {
            flush(h);
        }
        if (adx->fmt == 10 || adx->fmt == 20 || adx->fmt == 11 || adx->fmt == 15) {
            skip(h);
        }
    } else if (h->stat == 1) {
        ADXB_DecodeHeader(h);
    }
}

extern "C" {
void fn_801987B0(void) {
    for (int i = 0; i < 16; i++) {
        if (lbl_8025FFB8[i].used == 1) {
            exec(&lbl_8025FFB8[i]);
        }
    }
}

void fn_80198A40(Adxd* h) {
    exec(h);
}

// Feed the decoder its next input block, or end the stream.
void fn_80198CA8(Adxd* h) {
    Adxb* adx = h->adx;
    Sj* sji = h->sji;
    if (h->trapPos >= 0 && h->trapCnt >= h->trapPos && h->trap != 0) {
        h->trap(h->trapCtx);
    }
    if (h->aiff == 1 && sji->numData(1) == 0) {
        h->stat = 3;
        return;
    }
    sji->get(1, 0x7FFFFFFF, &h->ckIn);
    if (fn_8019C64C(adx) == 0 && h->ckIn.len >= 2) {
#ifdef PORT
        const unsigned char* d = (const unsigned char*)h->ckIn.data;
        unsigned short mark = (unsigned short)((d[0] << 8) | d[1]);
#else
        unsigned short mark = *(short*)h->ckIn.data;
#endif
        if (mark == 0x8001) {
            h->stat = 3;
            sji->unget(1, &h->ckIn);
            return;
        }
    }
    if (h->pos >= fn_8019C5BC(h->adx)) {
        h->stat = 3;
        sji->unget(1, &h->ckIn);
        return;
    }
    int spb = fn_8019C5C4(h->adx);
    if (h->sjo[0]->numData(0) / 2 < spb) {
        sji->unget(1, &h->ckIn);
        return;
    }
    if (fn_8019C64C(adx) == 10) {
        sji->unget(1, &h->ckIn);
    }
    fn_8019C454(adx, (const signed char*)h->ckIn.data, h->ckIn.len);
    fn_8019C43C(adx);
}

// Reserve output space and report it to the decoder.
short* fn_80198EB0(Adxd* h, int* offset, int* room, int* untilTrap) {
    Sj* sj = h->sjo[0];
    for (int i = 0; i < fn_8019C638(h->adx); i++) {
        h->sjo[i]->get(0, 0x4000, &h->ckOut[i]);
    }
    int buf = fn_801AA71C(sj);
    *offset = (int)(h->ckOut[0].data - (char*)buf) / 2;
    int n = h->ckOut[0].len / 2;
    *room = n < h->limit ? n : h->limit;
    if (h->trapPos >= 0) {
        *untilTrap = h->trapPos - h->trapCnt;
    } else {
        *untilTrap = 0x1FFFFFFF;
    }
    return fn_8019C654(h->adx);
}

void ADXB_DecodeHeader(Adxd* h) {
    Sj* sji = h->sji;
    Adxb* adx = h->adx;
    SjChunk ck;
    sji->get(1, 0x1000, &ck);
    if (ck.len < 16) {
        sji->unget(1, &ck);
        return;
    }
    int n = fn_8019C668(adx, (unsigned short*)ck.data, ck.len);
    if (n == 0 || n > ck.len) {
        sji->unget(1, &ck);
        return;
    }
    if (n < 0) {
        sji->unget(1, &ck);
        fn_8019E508(lbl_801E8708, lbl_801E8728);
        h->stat = 4;
        return;
    }
    h->hdrLen = n;
    if (fn_8019C64C(adx) == 4) {
        h->aiff = 1;
    }
    if (fn_8019C64C(adx) == 2) {
        memcpy(h->hdr, ck.data, ck.len < 0x40 ? ck.len : 0x40);
    }
    int fmt = fn_8019C64C(adx);
    if (fmt == 10 || fmt == 11 || fmt == 20 || fmt == 15) {
        sji->unget(1, &ck);
    } else {
        SjChunk rest;
        fn_801AB328(&ck, n, &ck, &rest);
        sji->put(0, &ck);
        sji->unget(1, &rest);
    }
    h->stat = 2;
}

void fn_801991A4(Adxd* h) {
    fn_8019C404(h->adx);
    h->stat = 0;
}

void fn_801991DC(Adxd* h) {
    h->hdrLen = 0;
    h->nsmpl = 0;
    h->nbyte = 0;
    h->pos = 0;
    h->limit = 0x7FFFFFFF;
    h->trapPos = -1;
    h->trapCnt = 0;
    h->trapByte = 0;
    h->aiff = 0;
    h->stat = 1;
}
}
