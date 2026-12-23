// CRI ADX stream slots (.text 0x801A1644..0x801A2054): slot state machine
// (adxstmf_stat_exec), the read pump and the start helpers.
// Slot layout: see cri_801a15a4.cpp (copies must stay in step).
// shortcut: the pending word lbl_80263DF4 is treated as a plain int set by fn_801AB3AC.

struct AdxStm {
    signed char used;     // 0x00: 1 = slot in use
    signed char stat;     // 0x01: 1 idle, 2 reading, 3 done, 4 error
    signed char busy;     // 0x02
    signed char count;    // 0x03: retries, capped by lbl_80263DF8
    void* src;            // 0x04: reader object (vtable)
    void* file;           // 0x08: cvFs handle
    int nsct;             // 0x0C
    int size;             // 0x10: bytes
    int ctx;              // 0x14
    int thr;              // 0x18
    int rd;               // 0x1C
    int acc20;            // 0x20
    int acc24;            // 0x24
    int bsize;            // 0x28
    int lim;              // 0x2C
    int pos;              // 0x30
    void (*cb)(void*);    // 0x34
    void* cbarg;          // 0x38
    int total;            // 0x3C
    signed char cancel;   // 0x40
    signed char act41;    // 0x41
    signed char stop42;   // 0x42
    signed char flag43;   // 0x43
    signed char flag44;   // 0x44
    signed char flag45;   // 0x45
    char pad46[6];        // 0x46..0x4B
    void* name1;          // 0x4C
    void* name2;          // 0x50
    int cur;              // 0x54
    int lim58;            // 0x58
};

// vtable slot at byte offset off of object o
#define VT(o, off) (*(void***)(o))[(off) / 4]

extern "C" {
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
void fn_801AC2C0(void);  // lock (stream state)
void fn_801AC230(void);  // unlock (stream state)
int fn_801AB3AC(void* flag);
void fn_801AB328(void* src, int n, void* dst, void* rest);
void* fn_801A78A8(void* name1, void* name2, int mode);
void fn_8019E508(const char* msg, void* name);
void cvFsClose(void* f);
int cvFsSeek(void* f, int off, int whence);
int cvFsTell(void* f);
int cvFsGetStat(void* f);
int cvFsReqRd(void* f, int n, int addr);
void cvFsStopTr(void* f);
void adxstmf_stat_exec(AdxStm* s);
void fn_801A18F4(AdxStm* s);
extern char lbl_801E9080[];
extern int lbl_80263DF4;     // pending word, cleared after a slot scan
extern int lbl_80263DF8;     // retry limit
extern int lbl_80263DFC;     // counter of finished reads without a source
extern AdxStm lbl_80263E00[40];

// scan the slot table if the pending word is set, then clear it
static void stmPump(void) {
    if (fn_801AB3AC(&lbl_80263DF4)) {
        for (int i = 0; i < 40; i++) {
            if (lbl_80263E00[i].used == 1) adxstmf_stat_exec(&lbl_80263E00[i]);
        }
        lbl_80263DF4 = 0;
    }
}

static void stmReset(AdxStm* s) {
    fn_801AC2C0();
    s->stat = 1;
    s->busy = 0;
    s->acc20 = 0;
    fn_801AC230();
}

// lock; a finished read keeps its flag44 handshake, anything else goes idle; unlock
static void stmEnd(AdxStm* s) {
    fn_801AC2C0();
    if (s->stat == 2 && s->busy == 1) {
        s->flag44 = 1;
        if (s->flag43 == 1) s->flag43 = 0;
    } else {
        s->stat = 1;
    }
    fn_801AC230();
}

static void stmBumpCount(AdxStm* s) {
    int thr = lbl_80263DF8;
    if (thr < 0) return;
    if (s->count < thr) {
        s->count++;
    } else {
        s->stat = 4;
    }
}

// ADX sector count of a byte size (C division, same as the retail srawi/addze pair)
static int stmSect(int bytes) {
    return bytes / 2048;
}

static int stmStart(AdxStm* s, int lim58) {
    fn_8019D7E8();
    s->pos = 0;
    s->count = 0;
    s->stat = (s->size == 0) ? 3 : 2;
    s->busy = 0;
    s->acc20 = 0;
    s->acc24 = 0;
    s->flag43 = 1;
    s->lim58 = lim58;
    fn_8019D7C8();
    return 1;
}

// open the file of a slot, measure it and set the byte size and the start sector
static void stmOpen(AdxStm* s, void* f) {
    cvFsSeek(f, 0, 2);
    int tell = cvFsTell(f);
    cvFsSeek(f, 0, 0);
    if (s->size == 0x7FFFF800) {
        s->size = tell << 11;
    } else {
        if (s->nsct > tell) s->nsct = tell;
        if (stmSect(s->size) + s->nsct > tell) s->size = (tell - s->nsct) << 11;
    }
    s->cur = 0;
    if (s->size < 0) s->cur = stmSect(s->size);
}

int fn_801A1644(AdxStm* s, void* dir) {
    s->bsize = (int)dir;  // the raw word, read back as the read clamp
    return 1;
}

int fn_801A1650(AdxStm* s, int thr, int ctx) {
    s->thr = thr;
    s->ctx = ctx;
    return 1;
}

// pump entry: scan the slots if the pending word is set
void fn_801A1660(void) {
    stmPump();
}

// one step of a slot: open, read, check, finish
void adxstmf_stat_exec(AdxStm* s) {
    if (s->busy == 0) {
        if (s->flag44 == 1) {
            s->flag44 = 0;
            if (s->flag43 == 0) s->stat = 1;
        }
        if (s->stop42 == 1) {
            void* f = s->file;
            if (f) {
                s->file = 0;
                cvFsClose(f);
            }
            s->stop42 = 0;
            s->flag45 = 0;
        }
        fn_801AC2C0();
        if (s->act41 == 1) {
            s->flag45 = 1;
            fn_801AC230();
            if (s->file == 0) {
                void* f = fn_801A78A8(s->name1, s->name2, 0);
                s->file = f;
                if (f == 0) {
                    fn_8019E508(lbl_801E9080, s->name1);
                    s->stat = 4;
                    s->flag45 = 0;
                    s->act41 = 0;
                    return;
                }
                stmOpen(s, f);
                s->act41 = 0;
            }
        } else {
            fn_801AC230();
        }
        if (s->flag43 == 1) s->flag43 = 0;
    }
    if (s->stat == 2 && s->flag45 == 1) fn_801A18F4(s);
}

// read pump for one slot
void fn_801A18F4(AdxStm* s) {
    void* src = s->src;
    int st = cvFsGetStat(s->file);
    fn_801AC2C0();
    if (s->busy == 1) {
        if (st == 1) {
            s->busy = 0;
            fn_801AC230();
            int n = s->rd << 11;
            int t18[2];
            int t10[2];
            fn_801AB328(&s->acc20, n, t18, t10);
            ((void (*)(void*, int, void*))VT(src, 0x20))(src, 1, t18);
            ((void (*)(void*, int, void*))VT(src, 0x1C))(src, 0, t10);
            s->cur += s->rd;
            s->pos += n;
            s->acc20 = 0;
            s->acc24 = 0;
            if (s->cur == s->lim && s->cb) s->cb(s->cbarg);
            int sz = stmSect(s->size);
            if (s->cur < sz) {
                unsigned p = (unsigned)s->pos >> 11;
                unsigned l = (unsigned)s->lim58;
                if (p >= l && l < 0xFFFF) s->stat = 3;
            } else {
                s->stat = 3;
            }
            s->count = 0;
        } else if (st == 3) {
            s->busy = 0;
            fn_801AC230();
            ((void (*)(void*, int, void*))VT(src, 0x1C))(src, 0, &s->acc20);
            s->acc20 = 0;
            s->acc24 = 0;
            stmBumpCount(s);
        } else {
            fn_801AC230();
        }
        return;
    }

    s->busy = 1;
    s->acc20 = 0;
    s->acc24 = 0;
    fn_801AC230();
    if (s->cancel == 1 || s->flag44 == 1) {
        s->busy = 0;
        return;
    }
    if (s->size == 0) {
        s->busy = 0;
        s->rd = 0;
        s->stat = 3;
        return;
    }
    if (src == 0 || *(void**)src == 0) {
        s->busy = 0;
        lbl_80263DFC++;
        return;
    }
    int pos = ((int (*)(void*, int))VT(src, 0x24))(src, 0);
    if (s->total - pos >= s->thr) {
        s->busy = 0;
        return;
    }
    int t8[2];
    ((void (*)(void*, int, int, void*))VT(src, 0x18))(src, 0, s->ctx, t8);
    int m = stmSect(t8[1]);
    int room = s->lim - s->cur;
    if (m < room) room = m;
    int k = stmSect(s->size) - s->cur;
    if (room < k) k = room;
    int n = s->bsize;
    if (k < n) n = k;
    cvFsSeek(s->file, s->nsct + s->cur, 0);
    s->rd = cvFsReqRd(s->file, n, t8[0]);
    s->acc20 = t8[0];
    s->acc24 = t8[1];
    if (s->rd > 0) return;
    ((void (*)(void*, int, void*))VT(src, 0x1C))(src, 0, &s->acc20);
    s->acc20 = 0;
    s->acc24 = 0;
    s->busy = 0;
    if (cvFsGetStat(s->file) == 3) stmBumpCount(s);
}

void fn_801A1CEC(AdxStm* s, int lim) {
    if (lim < 0) {
        s->lim = stmSect(s->size);
    } else {
        s->lim = lim;
    }
}

void fn_801A1D34(AdxStm* s, void (*cb)(void*), void* arg) {
    s->cb = cb;
    s->cbarg = arg;
}

// stop the slot: close, reset, wait for the pump to drain
void fn_801A1D40(AdxStm* s) {
    if (s->file && s->stop42 == 0) cvFsStopTr(s->file);
    stmReset(s);
    stmEnd(s);
    do {
        stmPump();
    } while (s->stat != 1 || s->acc20 != 0);
}

void fn_801A1E6C(AdxStm* s) {
    stmEnd(s);
}

int fn_801A1EDC(AdxStm* s, int lim58) {
    return stmStart(s, lim58);
}

int fn_801A1F64(AdxStm* s) {
    return stmStart(s, 0xFFFF);
}

int fn_801A1FE8(AdxStm* s) {
    if (s->file == 0) return 0;
    return s->cur;
}

int fn_801A2004(AdxStm* s, int ofs) {
    s->cur = ofs;
    if ((s->cur << 11) > s->size) s->cur = stmSect(s->size);
    return s->cur;
}
}
