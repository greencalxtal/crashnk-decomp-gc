// CRI ADXF (file streaming): stop and open of a handle, and the stop-all sweep
// (.text 0x801A6E00..0x801A73A8). Flags: cflags_engine in configure.py (GC/2.7).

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
    int f10;             // +0x10 size in bytes (fn_801A163C)
    int ofs;             // +0x14 read position
    int lsn;             // +0x18
    int reqsct;          // +0x1C
    int rdsct;           // +0x20
    void* buf;           // +0x24
    int bsize;           // +0x28
    void* dir;           // +0x2C (ADXF_Open stores 0x200 here)
    int top;             // +0x30
    int f34;             // +0x34 nsct argument of ADXF_Open
    void* f38;           // +0x38 first argument of ADXF_Open
    int f3c;             // +0x3C
    int f40;             // +0x40
};

struct AdxFHistory {
    signed char cmd;
    signed char done;
    unsigned short ncall;
    void* adxf;
    int nsct;
    void* buf;
};

// per-command call counters, byte offsets in the retail struct in the comment
struct AdxFCount {
    unsigned short z0;
    unsigned short cmd1;  // +0x2  ADXF_Open
    unsigned short z4;
    unsigned short cmd3;  // +0x6  ADXF_Stop
    unsigned short cmd4;  // +0x8  read
    unsigned short cmd5;  // +0xA  stop of a reading handle
};

extern "C" {
extern AdxF lbl_8026D260[16];
extern int lbl_8026CD38;              // history write index
extern AdxFCount lbl_8026CD3C;
extern AdxFHistory lbl_8026CD5C[16];
extern int lbl_8026CE5C;              // nonzero: invalidate the cache of buffers
extern char lbl_801E9AA8[];           // error messages
extern char lbl_801E9CA4[];
extern char lbl_801E9CDC[];

void fn_8019E588(const char* msg);
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
int fn_801A2054(void* stm);
int fn_801A1FE8(void* stm);
void fn_801A1D40(void* stm);
void fn_801A2060(void* stm);
void fn_801A2408(void* stm);
void fn_801A22F0(void* stm, void* a, int b, int c, unsigned int d);
int fn_801A163C(void* stm);
void* fn_801A270C(void* p, int size);
void fn_801A6910(void* buf, int size);
void* memset(void* p, int c, unsigned long n);
void ADXF_Stop(AdxF* f);
}

static inline void releaseSj(AdxF* f) {
    if (f->sj && f->sjflag == 0) {
        if (lbl_8026CE5C == 1) fn_801A6910(f->buf, f->bsize);
        Sj* sj = f->sj;
        f->sj = 0;
        sj->vtbl->Destroy(sj);
    }
}

// append one entry to the ring of 16 (the index wraps)
static void hpush(int cmd, int done, unsigned short ncall, void* adxf, int nsct, void* buf) {
    lbl_8026CD38 %= 16;
    AdxFHistory* h = &lbl_8026CD5C[lbl_8026CD38];
    h->cmd = (signed char)cmd;
    h->done = (signed char)done;
    h->ncall = ncall;
    h->adxf = adxf;
    h->nsct = nsct;
    h->buf = buf;
    lbl_8026CD38++;
}

extern "C" {

// stop every open handle
void fn_801A6E00(void) {
    AdxF* f = lbl_8026D260;
    for (int i = 0; i < 16; i++, f++) {
        if (f->used == 1) ADXF_Stop(f);
    }
}

void ADXF_Stop(AdxF* f) {
    lbl_8026CD3C.cmd3++;
    hpush(3, 0, lbl_8026CD3C.cmd3, f, -1, (void*)-1);
    if (!f) return;
    // only a handle that is reading is cancelled here; the others just get cleared below
    if (f->stat == 2) {
        lbl_8026CD3C.cmd5++;
        hpush(5, 0, lbl_8026CD3C.cmd5, f, -1, (void*)-1);
        if (!f->stm) {
            fn_8019E588(lbl_801E9AA8);
        } else {
            fn_801A1D40(f->stm);
            fn_8019D7E8();
            f->rdsct = fn_801A1FE8(f->stm) - f->ofs;
            releaseSj(f);
            f->stat = 1;
            fn_8019D7C8();
            hpush(5, 1, lbl_8026CD3C.cmd5, f, -1, (void*)-1);
        }
    }
    void* stm = f->stm;
    if (stm) {
        f->stm = 0;
        fn_801A2060(stm);
        fn_801A2408(stm);
    }
    memset(f, 0, 0x44);
    hpush(3, 1, lbl_8026CD3C.cmd3, f, -1, (void*)-1);
}

AdxF* ADXF_Open(void* a0, int a1) {
    lbl_8026CD3C.cmd1++;
    hpush(1, 0, lbl_8026CD3C.cmd1, a0, a1, (void*)-1);

    AdxF* f = 0;
    for (int i = 0; i < 16; i++) {
        if (lbl_8026D260[i].used == 0) {
            f = &lbl_8026D260[i];
            break;
        }
    }

    if (f) {
        f->stm = fn_801A270C(0, 0x100);
        if (!f->stm) {
            fn_8019E588(lbl_801E9CA4);
            f = 0;
        } else {
            f->stat = 1;
            f->lsn = 0;
            f->reqsct = 0;
            f->rdsct = 0;
            f->dir = (void*)0x200;
            f->sjflag = 0;
            f->sj = 0;
            f->stopnw = 0;
            f->used = 1;
        }
    }

    if (f) {
        int ret = 0;
        if (!a0) {
            fn_8019E588(lbl_801E9CDC);
            ret = -1;
        } else {
            f->f34 = a1;
            f->f38 = a0;
            f->ofs = 0;
            fn_801A22F0(f->stm, a0, a1, 0, 0xFFFFF);
            if (fn_801A2054(f->stm) == 4) {
                fn_801A2060(f->stm);
                ret = -1;
            } else {
                f->f10 = fn_801A163C(f->stm);
                f->fsize = f->f10 / 2048;
                f->f3c = 0;
                f->f40 = f->fsize;
            }
        }
        if (ret < 0) {
            ADXF_Stop(f);
            f = 0;
        }
    }

    hpush(1, 1, lbl_8026CD3C.cmd1, a0, a1, (void*)-1);
    return f;
}
}
