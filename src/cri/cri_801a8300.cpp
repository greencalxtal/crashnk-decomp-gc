// CRI ADX stream: field accessors, the DVD stream stop and the stream read
// (.text 0x801A8300..0x801A9134)

// one stream: the fields below, the DVD command block at +0x28 (100 bytes)
struct Stm {
    unsigned char b0;   // +0x0 slot in use (1)
    char pad1;
    unsigned char b2;   // +0x2 state: 0 idle, 1 done, 2 reading, 3 error
    char pad3[5];
    void* buf;          // +0x8
    int status;         // +0xC DVD command status
    int x10;            // +0x10 block size
    int x14;            // +0x14 limit
    int x18;
    int x1C;            // +0x1C position in blocks
    int x20;            // +0x20 bytes of the current transfer
    int x24;            // +0x24 length
    char cb[0x3C];      // +0x28 DVD command block
};

// the DVD state: the error callback (obj at +0xC, func at +0x10) and the 40 slots
struct AdxDvd {
    int st;             // +0x0
    unsigned char f4;   // +0x4
    char pad5[3];
    int f8;             // +0x8 set while DVDCancel runs
    void* obj;          // +0xC
    void (*func)(void* obj, const char* m, int lvl);  // +0x10
    Stm slots[40];      // +0x14
};

extern "C" {
extern AdxDvd lbl_8026DB28;
extern int lbl_8022D4B8;
extern const char lbl_801EAAC8[];
extern const char lbl_801EAAF4[];
extern const char lbl_801EAB0C[];
extern const char lbl_801EAB24[];
extern const char lbl_801EAB40[];
extern const char lbl_8026EAE0[];
}

static inline void adxErr(const char* m) {
    if (lbl_8026DB28.func) lbl_8026DB28.func(lbl_8026DB28.obj, m, 0);
}

extern "C" {

int DVDCancel(void* block);
int DVDGetCommandBlockStatus(const void* block);
int DVDGetDriveStatus(void);
int DVDClose(void* f);
int DVDOpen(const char* name, void* fi);
char* strcpy(char* d, const char* s);
char* strcat(char* d, const char* s);
unsigned long strlen(const char* s);
int DVDGetTransferredSize(void* block);
int DVDReadAsyncPrio(void* fi, void* addr, int len, int off, void (*cb)(int, void*), int prio);
int DVDReadPrio(void* fi, void* addr, int len, int off, int prio);
unsigned int OSGetTick(void);
void DCInvalidateRange(void* addr, unsigned int n);
void DCStoreRange(void* addr, unsigned int n);
void* memset(void* d, int c, unsigned long n);
void fn_801A82FC(int, void*);

// after a cancel: wait for the command to end (2000 ms at most), then clear the stream
static void adxStopWait(Stm* a) {
    AdxDvd* d = &lbl_8026DB28;
    void* cb = a->cb;
    unsigned int t0 = OSGetTick();
    unsigned int tpm = (unsigned int)(((unsigned long long)0x10624DD3u * (*(unsigned int*)0x800000F8 >> 2)) >> 32) >> 6;
    unsigned int start = t0 / tpm;
    unsigned int wrapAdd = 0xFFFFFFFFu - start;
    for (;;) {
        if (a->status == 0 || a->status == 10) break;
        a->status = DVDGetCommandBlockStatus(cb);
        d->st = a->status;
        unsigned int now = OSGetTick() / tpm;
        unsigned int el = (now < start) ? now + wrapAdd : now - start;
        if (el > 2000) {
            if (d->func) d->func(d->obj, lbl_801EAAC8 + 0xAC, (int)a);
            break;
        }
    }
    a->b2 = 0;
    d->f4 = 0;
    DVDGetCommandBlockStatus(cb);
    DVDGetDriveStatus();
}

int fn_801A8300(Stm* a) {
    if (a == 0) {
        adxErr(lbl_801EAAF4);
        return 0;
    }
    return a->x20;
}

void fn_801A8360(Stm* a, int sfreq) {
    if (a == 0) {
        adxErr(lbl_801EAB0C);
        return;
    }
    if (a->x10 % 32 != 0) {
        adxErr(lbl_801EAB24);
        return;
    }
    int x1c = a->x1C * a->x10;
    a->x10 = sfreq;
    a->x18 = (a->x10 + a->x14 - 1) / a->x10;
    a->x1C = x1c / a->x10;
    a->x20 = a->x24 * sfreq;
}

int fn_801A8444(Stm* a) {
    if (a == 0) {
        adxErr(lbl_801EAB40);
        return 0;
    }
    return a->x10;
}

int fn_801A84A4(Stm* a) {
    if (a == 0) {
        adxErr(lbl_801EAAF4);
        return 0;
    }
    return (signed char)a->b2;
}

void fn_801A8508(Stm* a) {
    AdxDvd* d = &lbl_8026DB28;
    if (a == 0) {
        adxErr(lbl_801EAAC8 + 0x2C);
        return;
    }
    if (a->b2 == 1 || a->b2 == 0) return;
    void* cb = a->cb;
    DVDGetCommandBlockStatus(cb);
    DVDGetDriveStatus();
    d->f8 = 1;
    int r = DVDCancel(cb);
    d->f8 = 0;
    if (r < 0) {
        if (d->func) d->func(d->obj, lbl_801EAAC8 + 0x90, (int)a);
        return;
    }
    adxStopWait(a);
}

int fn_801A86A8(Stm* a, int len, void* buf) {
    AdxDvd* d = &lbl_8026DB28;
    if (a == 0) {
        adxErr(lbl_801EAAC8 + 0x2C);
        return 0;
    }
    if (len < 0) {
        if (d->func) d->func(d->obj, lbl_801EAAC8 + 0xCC, (int)a);
        return 0;
    }
    if (buf == 0) {
        if (d->func) d->func(d->obj, lbl_801EAAC8 + 0xEC, (int)a);
        return 0;
    }
    if (a->b2 != 0 && a->b2 != 1) return 0;
    if (a->status != 0 && a->status != 10) return 0;
    for (int k = 0; k < 40; k++) {
        if (d->slots[k].b0 == 1 && d->slots[k].b2 == 2) return 0;
    }
    if (len == 0) {
        a->b2 = 1;
        d->f4 = 1;
        return 0;
    }
    a->x20 = 0;
    a->buf = buf;
    a->x24 = len;
    for (int k = 0; k < 40; k++) {
        Stm* s = &d->slots[k];
        if (s->b0 != 1 || s->b2 != 2) continue;
        s->status = DVDGetCommandBlockStatus(s->cb);
        d->st = s->status;
        if (s->status == 0) {
            int nbytes = s->x24 * s->x10;
            DCInvalidateRange(s->buf, nbytes);
            s->x20 = nbytes;
            s->x1C += s->x24;
            if (s->x1C * s->x10 > s->x14) {
                int excess = s->x1C * s->x10 - s->x14;
                unsigned char* p = (unsigned char*)s->buf + s->x20 - excess;
                memset(p, 0, excess);
                DCStoreRange(p, excess);
            }
            s->b2 = 1;
            d->f4 = 1;
        } else if (s->status == 10) {
            int got = DVDGetTransferredSize(s->cb);
            DCInvalidateRange(s->buf, got);
            d->f4 = 0;
            s->x20 = (got / s->x10) * s->x10;
            s->x1C += got / s->x10;
            s->b2 = 0;
        } else if (s->status == -1) {
            s->b2 = 3;
            d->f4 = 3;
        }
    }
    int p1 = a->x1C * a->x10;
    int p2 = a->x24 * a->x10;
    if (p1 + p2 > a->x14) {
        int rem = a->x14 - p1;
        if (rem < 0) {
            a->b2 = 1;
            d->f4 = 1;
            return len;
        }
        p2 = rem;
    }
    int rd = (p2 + 31) & ~31;
    DCInvalidateRange(buf, rd);
    int ret;
    if (lbl_8022D4B8 == 0) {
        ret = DVDReadAsyncPrio(a->cb, buf, rd, p1, fn_801A82FC, 2);
    } else {
        ret = DVDReadPrio(a->cb, buf, rd, p1, 2);
    }
    if (ret == 0) return 0;
    a->b2 = 2;
    d->f4 = 2;
    return a->x24;
}

int fn_801A8AD0(Stm* a) {
    if (a == 0) {
        adxErr(lbl_801EAAF4);
        return 0;
    }
    return a->x1C;
}

int fn_801A8B30(Stm* a, int v, int mode) {
    if (a == 0) {
        adxErr(lbl_801EAAF4);
        return 0;
    }
    if (mode == 0) a->x1C = v;
    else if (mode == 2) a->x1C = a->x18 + v;
    else if (mode == 1) a->x1C += v;
    int r = (a->x1C < a->x18) ? a->x1C : a->x18;
    a->x1C = (r > 0) ? r : 0;
    return a->x1C;
}

void fn_801A8BFC(Stm* a) {
    AdxDvd* d = &lbl_8026DB28;
    if (a == 0) return;
    if (a->b2 != 0 && a->b2 != 1) {
        void* cb = a->cb;
        DVDGetCommandBlockStatus(cb);
        DVDGetDriveStatus();
        d->f8 = 1;
        int r = DVDCancel(cb);
        d->f8 = 0;
        if (r < 0) {
            if (d->func) d->func(d->obj, lbl_801EAAC8 + 0x90, (int)a);
        } else {
            adxStopWait(a);
        }
    }
    DVDClose(a->cb);
    a->b0 = 0;
    memset(a, 0, 0x64);
}

// the path under the ADX root, with '\' as '/'
static void adxPath(char* buf, const char* path) {
    strcpy(buf, lbl_8026EAE0);
    strcat(buf, path);
    unsigned long n = strlen(buf);
    for (unsigned long i = 0; i < n; i++) {
        if (buf[i] == '\\') buf[i] = '/';
    }
}

Stm* fn_801A8DC0(const char* path, int unused, int mode) {
    AdxDvd* d = &lbl_8026DB28;
    if (path == 0) {
        adxErr(lbl_801EAAC8 + 0x110);
        return 0;
    }
    if (mode != 0) {
        adxErr(lbl_801EAAC8 + 0x134);
        return 0;
    }
    Stm* s = 0;
    for (int k = 0; k < 40; k++) {
        if (d->slots[k].b0 == 0) {
            s = &d->slots[k];
            break;
        }
    }
    if (s == 0) {
        adxErr(lbl_801EAAC8 + 0x158);
        return 0;
    }
    char buf[0x100];
    adxPath(buf, path);
    if (DVDOpen(buf, s->cb) == 0) {
        adxErr(lbl_801EAAC8 + 0x188);
        memset(s, 0, 0x64);
        return 0;
    }
    int length = *(int*)(s->cb + 0x34);
    s->x10 = 0x800;
    s->x14 = length < 0 ? 0x7FFFFFFF : length;
    s->x18 = (s->x10 + s->x14 - 1) / s->x10;
    s->x1C = 0;
    s->buf = 0;
    s->x24 = 0;
    s->x20 = 0;
    s->b2 = 0;
    s->b0 = 1;
    return s;
}

int fn_801A8FD0(const char* path) {
    if (path == 0) {
        adxErr(lbl_801EAAC8 + 0x1AC);
        return 0;
    }
    char buf[0x100];
    adxPath(buf, path);
    char fi[0x40];
    if (DVDOpen(buf, fi) == 0) {
        adxErr(lbl_801EAAC8 + 0x1D8);
        return 0;
    }
    int length = *(int*)(fi + 0x34);
    if (length < 0) length = 0x7FFFFFFF;
    if (DVDClose(fi) == 0) {
        adxErr(lbl_801EAAC8 + 0x208);
        return 0;
    }
    return length;
}

}
