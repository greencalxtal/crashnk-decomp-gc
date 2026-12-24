// CRI ADX: decoder pool and the ADXM worker threads (.text 0x801A5350..0x801A588C).
// Flags: cflags_engine in configure.py (GC/2.7).

#pragma optimize_for_size off

// ADX decoder slot (lbl_80264CB4[16], 0x3C bytes each)
struct AdxDecoder {
    int inUse;              // +0x00
    int index;              // +0x04
    int zero8;              // +0x08
    int state;              // +0x0C
    int result;             // +0x10
    int channels;           // +0x14
    const signed char* in;  // +0x18
    int nblk;               // +0x1C
    short* outL;            // +0x20
    short* outR;            // +0x24
    short hist[4];          // +0x28: histL[2] then histR[2]
    short c1;               // +0x30
    short c2;               // +0x32
    short key[3];           // +0x34: key, mult (+0x36), add (+0x38)
};

// ADXM worker state (lbl_80265078); the four OSThreads sit 0x318 apart
struct AdxmWork {
    int pad0;
    int refCount;           // +0x04
    int lockCount;          // +0x08
    int mwState;            // +0x0C
    int counterA;           // +0x10 (incremented by thread 1)
    int counterB;           // +0x14 (incremented by thread 2)
    int counterC;           // +0x18 (incremented by thread 3)
    int counterD;           // +0x1C (incremented by thread 4)
    int pad20;
    void* mainThread;       // +0x24
    char thread4[0x318];    // +0x28
    char thread2[0x318];    // +0x340
    char thread3[0x318];    // +0x658
    char thread1[0x318];    // +0x970
    int savedPriority;      // +0xC88
    int changing;           // +0xC8C
    int done90;             // +0xC90 (thread 3 finished)
    int loop94;             // +0xC94 (thread 3 runs while 1)
    int done98;             // +0xC98 (thread 2 finished)
    int loop9c;             // +0xC9C (thread 2 runs while 1)
    int doneA0;             // +0xCA0 (thread 4 finished)
    int loopA4;             // +0xCA4 (thread 4 runs while 1)
    int doneA8;             // +0xCA8 (thread 1 finished)
    int loopAC;             // +0xCAC (thread 1 runs while 1)
};

extern "C" {
extern AdxmWork lbl_80265078;
extern int lbl_8026507C;            // separate symbol: the refCount word (+0x4 of lbl_80265078)
extern int lbl_8022D430[6];         // thread priorities, [0] lock, [5] unlocked
extern AdxDecoder lbl_80264CB4[16];

void* memset(void*, int, unsigned long);
int fn_8019DE44(int a, int b, short* c1, short* c2);
void fn_801AB568(void);
void fn_801AB4C0(void);
void fn_801AB850(void (*fn)(void), int arg);
void fn_801AB840(void (*fn)(void), int arg);
void fn_801AB994(int a, void (*fn)(void), int arg);
void fn_801ABF10(const char* s);
extern char lbl_801E9820[];
void fn_801A5BD8(void);
void fn_801A5B6C(void);
void adxm_goto_mwidle_border(void);
void fn_801A5A80(void* param);
void fn_801A59D0(void* param);
void fn_801A5978(void* param);
void fn_801A58AC(void* param);

void* OSGetCurrentThread(void);
int OSCreateThread(void* thread, void (*func)(void*), void* param, void* stack,
                   unsigned long stackSize, int prio, unsigned short attr);
int OSResumeThread(void* thread);
int OSSuspendThread(void* thread);
void OSCancelThread(void* thread);
int OSSetThreadPriority(void* thread, int prio);

// clears the slot at p
void fn_801A5350(AdxDecoder* p) {
    if (p != 0) {
        p->inUse = 0;
        memset(p, 0, 0x3c);
    }
}

// reads the three key shorts of a slot
void fn_801A5388(const AdxDecoder* p, short* a, short* b, short* c) {
    short t = p->key[0];
    *a = t;
    t = p->key[1];
    *b = t;
    t = p->key[2];
    *c = t;
}

// writes the three key shorts of a slot
void fn_801A53A4(AdxDecoder* p, short a, short b, short c) {
    p->key[0] = a;
    p->key[1] = b;
    p->key[2] = c;
}

// saves the left/right history pairs into two short arrays
void fn_801A53B4(const AdxDecoder* p, short* h0, short* h1) {
    short t = p->hist[0];
    h0[0] = t;
    t = p->hist[1];
    h1[0] = t;
    t = p->hist[2];
    h0[1] = t;
    t = p->hist[3];
    h1[1] = t;
}

// restores the left/right history pairs from two short arrays
void fn_801A53D8(AdxDecoder* p, const short* h0, const short* h1) {
    short t = h0[0];
    p->hist[0] = t;
    t = h1[0];
    p->hist[1] = t;
    t = h0[1];
    p->hist[2] = t;
    t = h1[1];
    p->hist[3] = t;
}

// forwards the slot's coefficient shorts to fn_8019DE44
int fn_801A53FC(AdxDecoder* p, int rate, int arg) {
    return fn_8019DE44(arg, rate, &p->c1, &p->c2);
}

// allocates the first free slot (16 max); returns 0 when the pool is full
AdxDecoder* fn_801A542C(void) {
    int n;
    for (n = 0; n < 16; n++) {
        if (lbl_80264CB4[n].inUse == 0)
            break;
    }
    if (n == 16)
        return 0;
    AdxDecoder* p = &lbl_80264CB4[n];
    memset(p, 0, 0x3c);
    p->inUse = 1;
    p->index = n;
    p->zero8 = 0;
    p->state = 0;
    fn_8019DE44(500, 0xAC44, &p->c1, &p->c2);
    memset(p->hist, 0, 8);
    return p;
}

// clears the whole slot pool
void fn_801A5584(void) {
    memset(lbl_80264CB4, 0, 0x3C0);
}

// stops the worker threads once the last user releases them
void fn_801A55B4(void) {
    AdxmWork* g = &lbl_80265078;
    if (--g->refCount != 0)
        return;
    g->loopA4 = 0;
    OSSetThreadPriority(g->thread4, 1);
    while (g->doneA0 == 0)
        OSResumeThread(g->thread4);
    OSCancelThread(g->thread2);
    OSCancelThread(g->thread3);
    g->loopAC = 0;
    OSResumeThread(g->thread1);
    while (g->doneA8 == 0)
        OSResumeThread(g->thread1);
    fn_801AB4C0();
}

// nonzero while the worker threads are initialised
int fn_801A5658(void) {
    return lbl_8026507C != 0;
}

// first user: copies (or defaults) the priority table, creates and starts the four threads
void fn_801A5674(const int* cfg) {
    AdxmWork* g = &lbl_80265078;
    if (g->refCount == 0) {
        fn_801AB568();
        fn_801AB850(fn_801A5BD8, 0);
        fn_801AB840(fn_801A5B6C, 0);
        if (cfg == 0) {
            lbl_8022D430[0] = 1;
            lbl_8022D430[1] = 8;
            lbl_8022D430[2] = 0xc;
            lbl_8022D430[3] = 0xe;
            lbl_8022D430[4] = 0x10;
            lbl_8022D430[5] = 0x18;
        } else {
            for (int i = 0; i < 6; i++)
                lbl_8022D430[i] = cfg[i];
        }
        OSCreateThread(g->thread1, fn_801A5A80, 0, (char*)g + 0x6CB0 + 0x1000, 0x1000, lbl_8022D430[1], 1);
        OSCreateThread(g->thread2, fn_801A59D0, 0, (char*)g + 0x4CB0 + 0x2000, 0x2000, lbl_8022D430[2], 1);
        OSCreateThread(g->thread3, fn_801A5978, 0, (char*)g + 0x2CB0 + 0x2000, 0x2000, lbl_8022D430[3], 1);
        OSCreateThread(g->thread4, fn_801A58AC, 0, (char*)g + 0xCB0 + 0x2000, 0x2000, lbl_8022D430[5], 1);
        g->mainThread = OSGetCurrentThread();
        g->loop94 = 1;
        g->loopA4 = 1;
        g->loop9c = 1;
        g->loopAC = 1;
        g->done90 = 0;
        g->doneA0 = 0;
        g->done98 = 0;
        g->doneA8 = 0;
        g->changing = 0;
        OSResumeThread(g->thread2);
        OSResumeThread(g->thread3);
        OSResumeThread(g->thread4);
        fn_801AB994(6, adxm_goto_mwidle_border, 0);
    }
    g->refCount++;
}
}
