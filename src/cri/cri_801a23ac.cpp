// CRI ADX stream slots (.text 0x801A23AC..0x801A29C8): set file, destroy, create.
// Slot layout: see cri_801a15a4.cpp (copies must stay in step).

struct AdxStm {
    char used;     // 0x00: 1 = slot in use
    char stat;     // 0x01: 1 idle, 2 reading, 3 done, 4 error
    char busy;     // 0x02
    char count;    // 0x03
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
    char cancel;   // 0x40
    char act41;    // 0x41
    char stop42;   // 0x42
    char flag43;   // 0x43
    char flag44;   // 0x44
    char flag45;   // 0x45
    char pad46[6];        // 0x46..0x4B
    void* name1;          // 0x4C
    void* name2;          // 0x50
    int cur;              // 0x54
    int lim58;            // 0x58
};

#define VT(o, off) (*(void***)(o))[(off) / 4]

extern "C" {
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
void fn_801AC2C0(void);  // lock (stream state)
void fn_801AC230(void);  // unlock (stream state)
int fn_801AB3AC(void* flag);
void cvFsStopTr(void* f);
void adxstmf_stat_exec(AdxStm* s);
void* memset(void*, int, unsigned long);
extern int lbl_8022D418[];   // {small count, big first slot, big count}
extern int lbl_80263DF0;     // first slot of the small buffers
extern int lbl_80263DF4;     // pending word, cleared after a slot scan
extern AdxStm lbl_80263E00[40];
}

static inline void stmPump(void) {
    if (fn_801AB3AC(&lbl_80263DF4)) {
        for (int i = 0; i < 40; i++) {
            if (lbl_80263E00[i].used == 1) adxstmf_stat_exec(&lbl_80263E00[i]);
        }
        lbl_80263DF4 = 0;
    }
}

static inline void stmEnd(AdxStm* s) {
    fn_801AC2C0();
    if (s->stat == 2 && s->busy == 1) {
        s->flag44 = 1;
        if (s->flag43 == 1) s->flag43 = 0;
    } else {
        s->stat = 1;
    }
    fn_801AC230();
}

static inline void stmStop(AdxStm* s) {
    if (s->file && s->stop42 == 0) cvFsStopTr(s->file);
    fn_801AC2C0();
    s->stat = 1;
    s->busy = 0;
    s->acc20 = 0;
    fn_801AC230();
    stmEnd(s);
    do {
        stmPump();
    } while (s->stat != 1 || s->acc20 != 0);
}

extern "C" void fn_801A23AC(AdxStm* s, void* name1, void* name2, int nsct, int size) {
    fn_801AC2C0();
    s->nsct = nsct;
    s->size = size << 11;
    s->name1 = name1;
    s->name2 = name2;
    s->act41 = 1;
    fn_801AC230();
}

extern "C" void fn_801A2408(AdxStm* s) {
    if (s) {
        stmStop(s);
        stmStop(s);
        stmEnd(s);
        fn_801AC2C0();
        if (s->flag45 == 1) s->stop42 = 1;
        s->act41 = 0;
        fn_801AC230();
        while (s->flag45) stmPump();
        s->used = 0;
        memset(s, 0, sizeof(AdxStm));
    }
}

static inline AdxStm* stmAlloc(void* src, int first, int num) {
    AdxStm* s = 0;
    int i;
    for (i = 0; i < num; i++) {
        s = &lbl_80263E00[first + i];
        if (!s->used) break;
    }
    if (i == num) return 0;
    fn_8019D7E8();
    s->stat = 1;
    s->busy = 0;
    s->src = src;
    s->file = 0;
    s->nsct = 0;
    s->size = 0;
    s->bsize = 0x200;
    s->cur = 0;
    s->lim58 = 0xFFFFF;
    s->lim = s->size / 2048;
    if (s->size % 2048 > 0) s->lim++;
    if (s->src) {
        int a = ((int (*)(void*, int))VT(src, 0x24))(src, 1);
        int b = ((int (*)(void*, int))VT(src, 0x24))(src, 0);
        s->total = b + a;
        s->ctx = s->total;
        s->thr = s->total;
    }
    s->cancel = 0;
    s->used = 1;
    fn_8019D7C8();
    return s;
}

extern "C" AdxStm* fn_801A270C(void* src, int size) {
    if (size < 0x100) return stmAlloc(src, lbl_80263DF0, lbl_8022D418[0]);
    return stmAlloc(src, lbl_8022D418[1], lbl_8022D418[2]);
}
