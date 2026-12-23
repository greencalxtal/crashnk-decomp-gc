// CRI ADX stream slots (.text 0x801A2060..0x801A23AC): stop, finish and open a slot.
// Slot layout: see cri_801a15a4.cpp (copies must stay in step).

struct AdxStm {
    char used;     // 0x00: 1 = slot in use
    char stat;     // 0x01: 1 idle, 2 reading, 3 done, 4 error
    char busy;     // 0x02
    char count;    // 0x03: retries, capped by lbl_80263DF8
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

extern "C" {
void fn_8019D7E8(void);  // lock
void fn_8019D7C8(void);  // unlock
void fn_801AC2C0(void);  // lock (stream state)
void fn_801AC230(void);  // unlock (stream state)
int fn_801AB3AC(void* flag);
void cvFsStopTr(void* f);
void adxstmf_stat_exec(AdxStm* s);
extern int lbl_80263DF4;     // pending word, cleared after a slot scan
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

// lock; request the stop when the slot was flagged; clear act41; unlock
static void stmTail(AdxStm* s) {
    fn_801AC2C0();
    if (s->flag45 == 1) s->stop42 = 1;
    s->act41 = 0;
    fn_801AC230();
}

// stop the slot and wait until it is idle
void fn_801A2060(AdxStm* s) {
    if (s->file && s->stop42 == 0) cvFsStopTr(s->file);
    stmReset(s);
    stmEnd(s);
    do {
        stmPump();
    } while (s->stat != 1 || s->acc20 != 0);
    stmEnd(s);
    stmTail(s);
    while (s->flag45 != 0) stmPump();
}

void fn_801A225C(AdxStm* s) {
    stmEnd(s);
    stmTail(s);
}

// open a slot on name1/name2 for nsct sectors, then wait for the pump to drain it
void fn_801A22F0(AdxStm* s, void* name1, void* name2, int nsct, int nblk) {
    fn_801AC2C0();
    s->nsct = nsct;
    s->size = nblk << 11;
    s->name1 = name1;
    s->name2 = name2;
    s->act41 = 1;
    fn_801AC230();
    do {
        stmPump();
    } while (s->act41 != 0);
}
}
