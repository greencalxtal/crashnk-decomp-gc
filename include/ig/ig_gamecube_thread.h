// igGamecubeThread (OSThread at +0x38), its semaphore and the thread manager.
#ifndef IG_GAMECUBE_THREAD_H
#define IG_GAMECUBE_THREAD_H

#include "ig/ig_object.h"

// The SDK headers clash with include/dolphin/types.h, so the two OS structures
// are spelled out here with the SDK member layout.
struct OSContext {
    igU32 gpr[32];
    igU32 cr, lr, ctr, xer;
    igF64 fpr[32];
    igU32 fpscr_pad, fpscr;
    igU32 srr0, srr1;
    igU16 mode, state;
    igU32 gqr[8];
    igU32 psf_pad;
    igF64 psf[32];
};

struct OSThreadPair {  // queue (head, tail) or link (next, prev)
    void* first;
    void* second;
};

struct OSThread {
    OSContext context;
    igU16 state;
    igU16 attr;
    igS32 suspend;
    igS32 priority;
    igS32 base;
    void* val;
    void* queue;
    OSThreadPair link;
    OSThreadPair queueJoin;
    void* mutex;
    OSThreadPair queueMutex;
    OSThreadPair linkActive;
    igU8* stackBase;
    igU32* stackEnd;
    igS32 error;
    void* specific[2];
};

struct OSAlarm {
    void* handler;
    igU32 tag;
    igS64 fire;
    OSAlarm* prev;
    OSAlarm* next;
    igS64 period;
    igS64 start;
};

class ThreadSemaphore : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual igResult setInitialCount(igS32 count);  // +0x5C
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual igResult signal();  // +0x70
    virtual void v74();
    virtual igResult lock(igU8 wait);  // +0x78
};

class igGamecubeThread : public igObject {
public:
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98();
    virtual igU16 getStackAlignment();  // +0x9C

    igU8 _08[0x20 - 0x08];
    void* _stack;       // +0x20
    igU32 _stackSize;   // +0x24
    void* _28;
    igU8 _external;     // +0x2C: runs on _externalThread
    igU8 _2D[3];
    void* _result;      // +0x30
    igU8 _34[3];
    igU8 _running;      // +0x37
    OSThread _thread;   // +0x38
    OSThread* _externalThread;  // +0x350
    OSAlarm _alarm;     // +0x358
    ThreadSemaphore* _semaphore;  // +0x380
};

class ThreadManager : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void remove(igGamecubeThread* thread);  // +0x58
};
extern "C" ThreadManager* lbl_80233C80;

#endif
