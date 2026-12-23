// Engine unit .text 0x8003D11C..0x8003D3C8: igGamecubeSemaphore open/close/signal/wait.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

struct OSSemaphore;
extern "C" void OSInitSemaphore(OSSemaphore* sem, igS32 count);
extern "C" igS32 OSWaitSemaphore(OSSemaphore* sem);
extern "C" igS32 OSTryWaitSemaphore(OSSemaphore* sem);
extern "C" igS32 OSSignalSemaphore(OSSemaphore* sem);
extern "C" igS32 OSGetSemaphoreCount(void* sem);

/* igGamecubeSemaphore, 0x24 bytes. */
class igGamecubeSemaphore : public igObject {
public:
    char* _08;       /* name */
    igS32 _0C;       /* initial count */
    igU32 _10;       /* maximum count */
    igU8 _14;        /* initialised */
    igU8 _15[3];
    igU8 _18[0x0C];  /* OSSemaphore */

    OSSemaphore* sem() { return (OSSemaphore*)_18; }
};

/* Thread manager (lbl_80233C80). */
class ThreadManager : public igObject {
public:
    virtual void* getCurrentThread(); /* +0x50 */
};
extern "C" ThreadManager* lbl_80233C80;

static inline void* currentThread() {
    return lbl_80233C80->getCurrentThread();
}

extern "C" void fn_8003E854(void* thread);
extern "C" void fn_8003E894(void* thread);

/* Views of the semaphore vtable for the two forwarders. */
class SemaphoreSlots : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual igResult v70();
    virtual void v74();
    virtual igResult lock(igU8 wait); /* +0x78 */
};

extern "C" igResult fn_8003D11C(igGamecubeSemaphore* self) {
    OSInitSemaphore(self->sem(), self->_0C);
    self->_14 = 1;
    return lbl_802339D8;
}

extern "C" igResult fn_8003D170(igGamecubeSemaphore* self) {
    if (!self->_14)
        return lbl_802339DC;
    self->_14 = 0;
    return lbl_802339D8;
}

extern "C" igResult fn_8003D1A4(igGamecubeSemaphore* self) {
    if (!self->_14)
        return lbl_802339DC;
    if ((igU32)OSGetSemaphoreCount(self->sem()) < self->_10) {
        OSSignalSemaphore(self->sem());
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

extern "C" igResult fn_8003D22C(SemaphoreSlots* self) {
    return self->v70();
}

extern "C" igResult fn_8003D264(igGamecubeSemaphore* self, igU8 wait) {
    if (!self->_14)
        return lbl_802339DC;
    if (wait) {
        void* thread = currentThread();
        fn_8003E854(thread);
        OSWaitSemaphore(self->sem());
        fn_8003E894(thread);
    } else {
        if (OSTryWaitSemaphore(self->sem()) > 0)
            return lbl_802339D8;
        return lbl_802339DC;
    }
    return lbl_802339D8;
}

extern "C" igResult fn_8003D334(igGamecubeSemaphore* self) {
    if (!self->_14)
        return lbl_802339DC;
    OSWaitSemaphore(self->sem());
    return lbl_802339D8;
}

extern "C" igResult fn_8003D38C(SemaphoreSlots* self) {
    return self->lock(0);
}
