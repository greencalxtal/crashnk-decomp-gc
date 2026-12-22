// CRI ADXF (file streaming): status, server and read request
// (.text 0x801A6930..0x801A6E00). Flags: cflags_engine in configure.py (GC/2.7).

struct Sj;
struct SjIf {
    void* pad[3];
    void (*Destroy)(Sj* sj);  // +0xC
};
struct Sj {
    SjIf* vtbl;
};

struct AdxF {
    signed char used;    // +0x00
    signed char stat;    // +0x01: 1 stop, 2 reading, 3 end, 4 error
    signed char sjflag;  // +0x02: nonzero = sj not owned
    signed char stopnw;  // +0x03: stop requested
    void* stm;           // +0x04
    Sj* sj;              // +0x08
    int fsize;           // +0x0C sectors
    int pad10;
    int ofs;             // +0x14 read position
    int lsn;             // +0x18
    int reqsct;          // +0x1C
    int rdsct;           // +0x20
    void* buf;           // +0x24
    int bsize;           // +0x28
    void* dir;           // +0x2C
    int top;             // +0x30
    char pad34[0x44 - 0x34];
};

struct AdxFHistory {
    signed char cmd;
    signed char done;
    unsigned short ncall;
    void* adxf;
    int nsct;
    void* buf;
};

struct AdxFCount {
    char pad[8];
    unsigned short ncall;  // of the read command
};

extern "C" {
extern AdxF lbl_8026D260[16];
extern int lbl_8026CD38;              // history write index
extern AdxFCount lbl_8026CD3C;
extern AdxFHistory lbl_8026CD5C[16];
extern int lbl_8026CE5C;              // nonzero: invalidate the cache of buffers
extern char lbl_801E998C[];           // error messages
extern char lbl_801E9B50[];
extern char lbl_801E9918[];

void fn_8019E588(const char* msg);
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
int fn_801A2054(void* stm);
int fn_801A1FE8(void* stm);
void fn_801A1D40(void* stm);
void fn_801A1CEC(void* stm, int arg);
void fn_801A15A4(void* stm, Sj* sj);
void fn_801A1644(void* stm, void* dir);
void fn_801A1634(void* stm, int arg);
void fn_801A2004(void* stm, int ofs);
void fn_801A1EDC(void* stm, int nsct);
Sj* fn_801AAE04(void* buf, int size, int xsize);
void fn_801A6910(void* buf, int size);
int fn_801A6B3C(AdxF* f, int nsct, void* buf);
}

static inline void releaseSj(AdxF* f) {
    if (f->sj && f->sjflag == 0) {
        if (lbl_8026CE5C == 1) fn_801A6910(f->buf, f->bsize);
        Sj* sj = f->sj;
        f->sj = 0;
        sj->vtbl->Destroy(sj);
    }
}

static inline void addHistory(int done, AdxF* f, int nsct, void* buf) {
    if (done == 0) lbl_8026CD3C.ncall++;
    lbl_8026CD38 %= 16;
    AdxFHistory* h = &lbl_8026CD5C[lbl_8026CD38];
    h->cmd = 4;
    h->done = done;
    h->ncall = lbl_8026CD3C.ncall;
    h->adxf = f;
    h->nsct = nsct;
    h->buf = buf;
    lbl_8026CD38++;
}

extern "C" {

int ADXF_GetStat(AdxF* f) {
    if (!f) {
        fn_8019E588(lbl_801E998C);
        return -3;
    }
    return f->stat;
}

// server: advance every open handle
void fn_801A6970(void) {
    fn_8019D7E8();
    AdxF* f = lbl_8026D260;
    for (int i = 0; i < 16; i++, f++) {
        if (f->used != 1) continue;
        if (f->stat == 2) {
            f->stat = fn_801A2054(f->stm);
            f->rdsct = fn_801A1FE8(f->stm) - f->ofs;
            if (f->stat == 3 || f->stat == 4) {
                f->ofs += f->rdsct;
                releaseSj(f);
            }
        }
        if (f->stopnw == 1) {
            if (fn_801A2054(f->stm) == 1) {
                f->rdsct = fn_801A1FE8(f->stm) - f->ofs;
                releaseSj(f);
                f->stat = 1;
                f->stopnw = 0;
            }
        }
    }
    fn_8019D7C8();
}

int ADXF_ReadNw(AdxF* f, int nsct, void* buf) {
    if ((unsigned long)buf & 0x1F) {
        fn_8019E588(lbl_801E9B50);
        return -3;
    }
    return fn_801A6B3C(f, nsct, buf);
}

// start reading nsct sectors into buf; returns the sectors requested
int fn_801A6B3C(AdxF* f, int nsct, void* buf) {
    addHistory(0, f, nsct, buf);
    if (!f) {
        fn_8019E588(lbl_801E9918 + 0x26C);
        return -3;
    }
    if (nsct < 0) {
        fn_8019E588(lbl_801E9918 + 0x294);
        return -3;
    }
    if (!buf) {
        fn_8019E588(lbl_801E9918 + 0x2C0);
        return -3;
    }
    if (f->stat == 2) return 0;
    if (f->sj) {
        fn_8019E588(lbl_801E9918 + 0x2E8);
        return -1;
    }
    int bytes = nsct << 11;
    Sj* sj = fn_801AAE04(buf, bytes, 0);
    if (!sj) return -2;
    f->buf = buf;
    f->bsize = bytes;
    fn_8019D7E8();
    if (lbl_8026CE5C == 1) fn_801A6910(f->buf, f->bsize);
    if (fn_801A2054(f->stm) != 1) fn_801A1D40(f->stm);
    fn_8019D7E8();
    f->lsn = f->top + f->ofs;
    int n = f->fsize - f->ofs;
    if (nsct < n) n = nsct;
    f->reqsct = n;
    int ret = 0;
    f->rdsct = 0;
    if (f->reqsct == 0) {
        f->stat = 3;
    } else {
        fn_801A1CEC(f->stm, -1);
        fn_801A15A4(f->stm, sj);
        fn_801A1644(f->stm, f->dir);
        f->stat = 2;
        f->stopnw = 0;
        fn_801A1634(f->stm, 0);
        fn_801A2004(f->stm, f->ofs);
        fn_801A1EDC(f->stm, f->reqsct);
        ret = f->reqsct;
    }
    fn_8019D7C8();
    if (ret <= 0)
        sj->vtbl->Destroy(sj);
    else
        f->sj = sj;
    f->sjflag = 0;
    fn_8019D7C8();
    addHistory(1, f, nsct, buf);
    return ret;
}
}
