// CRI ADXM thread framework (.text 0x801A5BD8..0x801A5C8C): lock. Flags:
// cflags_engine in configure.py (GC/2.7).

#pragma optimize_for_size off

struct AdxmWork {
    char pad0[8];
    int lockCount;          // +0x008
    char pad1[0x970 - 0xC];
    char thread[0x318];     // +0x970 OSThread
    int savedPriority;      // +0xC88
    int changing;           // +0xC8C
};

extern "C" {
extern AdxmWork lbl_80265078;
extern int lbl_8022D430[];  // priority used while locked

int OSDisableInterrupts(void);
void OSRestoreInterrupts(int level);
int OSDisableScheduler(void);
int OSEnableScheduler(void);
void* OSGetCurrentThread(void);
int OSGetThreadPriority(void* thread);
int OSSetThreadPriority(void* thread, int priority);
int OSResumeThread(void* thread);

// nestable lock: raises the caller's priority on the first entry
void fn_801A5BD8(void) {
    AdxmWork* w = &lbl_80265078;
    if (w->lockCount == 0) {
        int intr = OSDisableInterrupts();
        OSDisableScheduler();
        w->changing = 1;
        void* thread = OSGetCurrentThread();
        int priority = OSGetThreadPriority(thread);
        OSSetThreadPriority(thread, lbl_8022D430[0]);
        w->savedPriority = priority;
        w->changing = 0;
        OSEnableScheduler();
        OSRestoreInterrupts(intr);
        OSResumeThread(w->thread);
    }
    w->lockCount++;
}
}
