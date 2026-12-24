// CRI ADXM worker threads and the mwidle border step (.text 0x801A58AC..0x801A5BD8).
// Flags: cflags_engine in configure.py (GC/2.7).

#pragma optimize_for_size off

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

// callback slot (lbl_8022D448): function and its argument
struct AdxmCb {
    void (*fn)(int);
    int arg;
};

extern "C" {
extern AdxmWork lbl_80265078;
extern int lbl_8022D430[6];         // thread priorities, [0] lock, [5] unlocked
extern AdxmCb lbl_8022D448;
extern int lbl_8025F3B0;            // tick counter bumped by thread 2
extern char lbl_801E9820[];

int fn_801AB600(void);
int fn_801AB720(void);
int fn_801AB7B0(void);
void fn_801ABF10(const char* s);
void VIWaitForRetrace(void);

void* OSGetCurrentThread(void);
int OSResumeThread(void* thread);
int OSSuspendThread(void* thread);
int OSSetThreadPriority(void* thread, int prio);

// thread 4: runs the callback while not suspended by the mwidle border
void fn_801A58AC(void* param) {
    AdxmWork* g = &lbl_80265078;
    while (g->loopA4 == 1) {
        g->counterD++;
        if (fn_801AB600() != 0 && g->mwState != 1)
            continue;
        if (g->mwState == 1) {
            g->mwState = 0;
            OSSetThreadPriority(g->thread4, lbl_8022D430[5]);
        }
        if (lbl_8022D448.fn != 0)
            lbl_8022D448.fn(lbl_8022D448.arg);
        OSSuspendThread(g->thread4);
    }
    g->doneA0 = 1;
}

// thread 3: ticks the retrace counter while running
void fn_801A5978(void* param) {
    AdxmWork* g = &lbl_80265078;
    while (g->loop94 == 1) {
        VIWaitForRetrace();
        g->counterC++;
        fn_801AB720();
    }
    g->done90 = 1;
}

// thread 2: retrace loop, wakes thread 4 and runs the callback
void fn_801A59D0(void* param) {
    AdxmWork* g = &lbl_80265078;
    AdxmCb* cb = &lbl_8022D448;
    while (g->loop9c == 1) {
        VIWaitForRetrace();
        g->counterB++;
        lbl_8025F3B0++;
        fn_801AB7B0();
        if (g->doneA0 == 0) {
            OSResumeThread(g->thread4);
            if (cb->fn != 0)
                cb->fn(cb->arg);
        }
    }
    g->done98 = 1;
}

// thread 1: counts until told to stop
void fn_801A5A80(void* param) {
    AdxmWork* g = &lbl_80265078;
    while (g->loopAC == 1)
        g->counterA++;
    g->doneA8 = 1;
}

// switches thread 4 into the mwidle border state and waits for it to run
void adxm_goto_mwidle_border(void) {
    AdxmWork* g = &lbl_80265078;
    if (g->doneA0 == 1)
        return;
    g->mwState = 1;
    OSSetThreadPriority(g->thread4, lbl_8022D430[0]);
    int i = 0;
    while (i < 0xBEBC200) {
        OSResumeThread(g->thread4);
        if (g->mwState == 0)
            break;
        i++;
    }
    if (i == 0xBEBC200)
        fn_801ABF10(lbl_801E9820);
    OSSetThreadPriority(g->thread4, lbl_8022D430[5]);
}

// last lock release: restores the main thread priority and suspends thread 1
void fn_801A5B6C(void) {
    AdxmWork* g = &lbl_80265078;
    g->lockCount--;
    if (g->lockCount == 0) {
        void* cur = OSGetCurrentThread();
        OSSuspendThread(g->thread1);
        OSSetThreadPriority(cur, g->savedPriority);
    }
}
}
