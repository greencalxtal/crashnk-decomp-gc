// cri unit .text 0x8019EAC4-0x801A079C
// CRI ADX encoder handle: create/destroy/start, the server step and the header
// writer. Field offsets are read from the retail asm.

struct CriChunk {
    unsigned char* data;
    int len;
};

struct CriSj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void get(int id, int len, CriChunk* ck);
    virtual void unget(int id, CriChunk* ck);
    virtual void put(int id, CriChunk* ck);
};

struct AdxPred {  // 0x0C
    char used;
    char pad1[0xB];
};

struct AdxChEnc {  // 0x90
    char used;
    char pad1[0x13];
    int num;  // 0x14
    char pad18[0x70];
    AdxPred* pred;  // 0x88
    int pad8C;
};

struct AdxWork {  // 0x9D0
    int count;
    char pad4[0xC];
    AdxChEnc ch[16];   // 0x10
    AdxPred pred[16];  // 0x910
};

struct AdxPlayer {  // 0x2F0
    char used;          // 0x00
    signed char stat;   // 0x01
    char nsj;           // 0x02
    signed char eos;    // 0x03
    CriSj* sj[2];       // 0x04
    CriSj* chan;        // 0x0C
    char pad10[0x18];
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int total;          // 0x3C
    int x40;
    int nsmpl;          // 0x44
    int hdrSize;        // 0x48
    int type;           // 0x4C
    int blockSize;      // 0x50
    int bits;           // 0x54
    int nch;            // 0x58
    int rate;           // 0x5C
    int x60;
    int cutoff;         // 0x64
    int x68;
    int loops;          // 0x6C
    int x70;
    int x74;
    int x78;
    int x7C;
    AdxChEnc* out[2];   // 0x80
    char pad88[0x240];
    short x2C8;
    short x2CA;
    short x2CC;
    short x2CE;
    short key;          // 0x2D0
    char pad2D2[4];
    unsigned char ainf;  // 0x2D6
    unsigned char id[16];  // 0x2D7
    char pad2E7;
    short x2E8;
    short x2EA;
    short x2EC;
    short pad2EE;
};

extern "C" {
void* memcpy(void*, const void*, unsigned long);
void* memset(void*, int, unsigned long);
unsigned long strlen(const char*);
void fn_8019D7C8(void);
void fn_8019D7E8(void);
unsigned int fn_8019D818(int arg0, int arg1, int arg2, unsigned int arg3);
int fn_801A079C(AdxPlayer* p);
int fn_801A09CC(AdxPlayer* p);
extern const char* lbl_8022D414;
extern AdxWork lbl_80261CA0;
extern AdxPlayer lbl_80262670[];
}

// big endian writers: 1 on success, 0 if the ring is full
static inline int put8(CriSj* sj, unsigned char v) {
    CriChunk ck;
    sj->get(0, 1, &ck);
    if (ck.len < 1) {
        sj->unget(0, &ck);
        return 0;
    }
    memcpy(ck.data, &v, 1);
    sj->put(1, &ck);
    return 1;
}

static inline int put16(CriSj* sj, short v) {
    CriChunk ck;
    sj->get(0, 2, &ck);
    if (ck.len < 2) {
        sj->unget(0, &ck);
        return 0;
    }
    ck.data[0] = (unsigned char)(v >> 8);
    ck.data[1] = (unsigned char)v;
    sj->put(1, &ck);
    return 1;
}

static inline int put32(CriSj* sj, int v) {
    CriChunk ck;
    sj->get(0, 4, &ck);
    if (ck.len < 4) {
        sj->unget(0, &ck);
        return 0;
    }
    ck.data[0] = (unsigned char)(v >> 24);
    ck.data[1] = (unsigned char)(v >> 16);
    ck.data[2] = (unsigned char)(v >> 8);
    ck.data[3] = (unsigned char)v;
    sj->put(1, &ck);
    return 1;
}

static inline int putData(CriSj* sj, const void* src, int len) {
    CriChunk ck;
    sj->get(0, len, &ck);
    if (ck.len < len) {
        sj->unget(0, &ck);
        return 0;
    }
    memcpy(ck.data, src, (unsigned short)len);
    sj->put(1, &ck);
    return len;
}

// the retail code takes no mark on the predictor, so channels share it
static inline AdxPred* allocPred() {
    int i;
    for (i = 0; i < 16; i++) {
        if (!lbl_80261CA0.pred[i].used) break;
    }
    return i < 16 ? &lbl_80261CA0.pred[i] : 0;
}

static inline AdxChEnc* allocCh(int num) {
    AdxPred* pred = allocPred();
    if (!pred) return 0;
    int i;
    for (i = 0; i < 16; i++) {
        if (!lbl_80261CA0.ch[i].used) break;
    }
    // a full table still overwrites the last entry, as retail does
    AdxChEnc* c = &lbl_80261CA0.ch[i < 16 ? i : 15];
    c->num = num;
    c->pred = pred;
    if (i >= 16) return 0;
    c->used = 1;
    return c;
}

static inline void freeCh(AdxChEnc* c) {
    if (c) {
        c->used = 0;
        memset(c, 0, sizeof(AdxChEnc));
    }
}

#pragma optimize_for_size off
#pragma use_lmw_stmw on

extern "C" {
void fn_8019EAC4(AdxPlayer* p) {
    for (;;) {
        if (p->eos == 0) {
            do {
                int n = fn_801A09CC(p);
                if (n == 0) return;
                p->x2C += n;
            } while (p->x30 < p->total);
            p->eos = 1;
        } else {
            if (fn_801A079C(p) > 0) {
                p->stat = 3;
            }
            return;
        }
    }
}

void fn_8019EB50(AdxPlayer* p, int nch, int rate, int total) {
    p->nch = nch;
    p->rate = rate;
    p->total = total;
    p->x60 = total;
    p->hdrSize = 0x11C;
}

void fn_8019EB6C(AdxPlayer* p) {
    p->eos = 1;
}

void fn_8019EB78(AdxPlayer* p) {
    for (int i = 0; i < p->nch; i++) {
        int len = p->x68 * 2;
        if (len > 0) {
            CriChunk ck;
            p->sj[i]->get(0, len, &ck);
            if (ck.len != len) {
                p->sj[i]->unget(0, &ck);
                for (;;) {
                }
            }
            memset(ck.data, 0, ck.len);
            p->sj[i]->put(1, &ck);
        }
    }
    p->x28 = 0;
    p->x2C = 0;
    p->x30 = 0;
    p->eos = 0;
    p->stat = 1;
}

void fn_8019EC7C(AdxPlayer* p) {
    if (p) {
        fn_8019D7E8();
        if (p->out[0]) freeCh(p->out[0]);
        if (p->out[1]) freeCh(p->out[1]);
        memset(p, 0, 4);
        fn_8019D7C8();
    }
}

AdxPlayer* fn_8019ED08(int n, CriSj** sj, CriSj* chan) {
    int i;
    for (i = 0; i < 8; i++) {
        if (!lbl_80262670[i].used) break;
    }
    if (i == 8) return 0;
    AdxPlayer* p = &lbl_80262670[i];
    p->nsj = n;
    for (int j = 0; j < n; j++) {
        p->sj[j] = sj[j];
    }
    p->chan = chan;
    p->stat = 0;
    p->x28 = 0;
    p->x2C = 0;
    p->x30 = 0;
    p->x34 = 0x7FFF0000;
    p->hdrSize = fn_8019D818(0, 0, 4, 4);
    p->type = 3;
    p->nch = n;
    p->rate = 44100;
    p->bits = 4;
    p->blockSize = 18;
    p->nsmpl = (p->blockSize - 2) * 8 / p->bits;
    p->x60 = 0x7FFF0000;
    p->cutoff = 500;
    p->x68 = 0;
    p->loops = 0;
    p->x70 = 0;
    p->x74 = 0;
    p->x78 = 0;
    p->x7C = 0;
    p->x38 = 0;
    p->total = 0;
    p->x40 = p->nsmpl * ((p->x60 - 1) / p->nsmpl + 1);
    p->out[0] = allocCh(p->nsmpl);
    p->out[1] = allocCh(p->nsmpl);
    p->x2CC = 0;
    p->x2C8 = 0;
    p->x2CE = 0;
    p->x2CA = 0;
    p->ainf = 0;
    p->x2E8 = 0;
    p->x2EA = -128;
    p->x2EC = -128;
    memset(p->id, 0, 16);
    p->used = 1;
    return p;
}

void fn_8019F32C(void) {
    lbl_80261CA0.count--;
    memset(lbl_80262670, 0, 8 * sizeof(AdxPlayer));
}

void fn_8019F370(void) {
    lbl_80261CA0.count++;
    memset(lbl_80262670, 0, 8 * sizeof(AdxPlayer));
}

// write the stream header; returns its size, 0 if it does not fit
int fn_8019F3B4(AdxPlayer* p, CriSj* out) {
    int len = strlen(lbl_8022D414);
    CriChunk ck;
    out->get(0, 0x7FFFFFFF, &ck);
    int room = ck.len;
    out->unget(0, &ck);
    if (room < p->hdrSize + 4) return 0;

    if (put16(out, (short)0x8000) != 1) return 0;
    if (put16(out, p->hdrSize) != 1) return 0;
    if (put8(out, p->type) != 1) return 0;
    if (put8(out, p->blockSize) != 1) return 0;
    if (put8(out, p->bits) != 1) return 0;
    if (put8(out, p->nch) != 1) return 0;
    if (put32(out, p->rate) != 1) return 0;
    if (put32(out, p->x60) != 1) return 0;
    if (put16(out, p->cutoff) != 1) return 0;
    if (put8(out, 4) != 1) return 0;
    if (put8(out, p->key != 0 ? 8 : 0) != 1) return 0;
    if (put32(out, 0) != 1) return 0;
    if (put16(out, p->x2C8) != 1) return 0;
    if (put16(out, p->x2CC) != 1) return 0;
    if (put16(out, p->x2CA) != 1) return 0;
    if (put16(out, p->x2CE) != 1) return 0;
    int pos = 0x1C;
    if (p->loops > 0) {
        if (put16(out, p->x68) != 1) return 0;
        if (put16(out, p->loops) != 1) return 0;
        pos = 0x20;
        for (int i = 0; i < p->loops; i++) {
            if (put16(out, i) != 1) return 0;
            if (put16(out, 1) != 1) return 0;
            if (put32(out, p->x70) != 1) return 0;
            if (put32(out, p->x74) != 1) return 0;
            if (put32(out, p->x78) != 1) return 0;
            if (put32(out, p->x7C) != 1) return 0;
            pos += 0x14;
        }
    }
    if (p->ainf == 1) {
        if (p->loops == 0) {
            if (put32(out, 0) != 1) return 0;
            pos += 4;
        }
        if (put32(out, 0x41494E46) != 1) return 0;  // "AINF"
        if (put32(out, 0x18) != 1) return 0;
        if ((unsigned int)putData(out, p->id, 16) != 16) return 0;
        if (put16(out, p->x2E8) != 1) return 0;
        if (put16(out, 0) != 1) return 0;
        if (put16(out, p->x2EA) != 1) return 0;
        if (put16(out, p->x2EC) != 1) return 0;
        pos += 0x20;
    }
    unsigned char zero = 0;
    int end = p->hdrSize - len;
    while (pos < end) {
        if (put8(out, zero) != 1) return 0;
        pos++;
    }
    if (putData(out, lbl_8022D414, len) != len) return 0;
    return pos + len + 4;
}
}
