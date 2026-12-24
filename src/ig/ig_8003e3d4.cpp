// igGamecubeThread: forwarders, start, exit and cancel state. Thread object:\n// OSThread at +0x38, state bytes +0x2C..+0x37, semaphore at +0x380.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
int OSCreateThread(void* thread, void* (*func)(void*), void* param, void* stack, igU32 size, int prio, igU16 attr);
int OSResumeThread(void* thread);
int OSSetThreadPriority(void* thread, int prio);
void OSExitThread(void* value);
void* fn_8003DC50(void* self);
void fn_8003E144(void* self);
extern void* lbl_80233C80; /* thread manager */
}

typedef igResult (*ResultFn)(void*);

extern "C" igResult fn_8003E3D4(void* self) { return ((ResultFn)VF(self, 0xA4))(self); }
extern "C" igResult fn_8003E40C(void* self) { return ((ResultFn)VF(self, 0x60))(self); }
extern "C" igResult fn_8003E444(void* self) { return ((ResultFn)VF(self, 0xAC))(self); }
extern "C" igResult fn_8003E47C(void* self) { return ((ResultFn)VF(self, 0xB4))(self); }
extern "C" igResult fn_8003E4B4(void* self) { return ((ResultFn)VF(self, 0xBC))(self); }

/* retail fn_8003E4EC: creates and starts the thread. */
extern "C" igResult fn_8003E4EC(void* self) {
    if (FLD(void*, self, 0x28) == 0)
        return lbl_802339DC;
    if (((igU8(*)(void*))VF(self, 0x74))(self))
        return lbl_802339DC;
    ((void (*)(void*, void*))VF(lbl_80233C80, 0x54))(lbl_80233C80, self);
    if (!OSCreateThread((igU8*)self + 0x38, fn_8003DC50, self,
                        (igU8*)FLD(void*, self, 0x20) + FLD(igU32, self, 0x24),
                        FLD(igU32, self, 0x24), 0x1F, 1))
        return lbl_802339DC;
    void* sem = FLD(void*, self, 0x380);
    if (((igU8(*)(void*))VF(sem, 0x58))(sem)) {
        sem = FLD(void*, self, 0x380);
        ((ResultFn)VF(sem, 0x54))(sem);
    }
    sem = FLD(void*, self, 0x380);
    ((ResultFn)VF(sem, 0x50))(sem);
    OSResumeThread((igU8*)self + 0x38);
    return lbl_802339D8;
}

extern "C" igU8 fn_8003E628(void* self) { return FLD(igU8, self, 0x37); }

extern "C" igResult fn_8003E630(void* self) {
    if (!FLD(igU8, self, 0x2C) && ((igU8(*)(void*))VF(self, 0x74))(self))
        return ((ResultFn)VF(self, 0xA4))(self);
    return lbl_802339DC;
}

extern "C" igResult fn_8003E6B4(void* self, igU8 wait, igU32* out) {
    void* sem = FLD(void*, self, 0x380);
    if (!((igU8(*)(void*))VF(sem, 0x58))(sem))
        return lbl_802339DC;
    sem = FLD(void*, self, 0x380);
    igResult r = ((igResult(*)(void*, igU8))VF(sem, 0x78))(sem, wait);
    if (r.value != lbl_802339DC.value) {
        sem = FLD(void*, self, 0x380);
        ((ResultFn)VF(sem, 0x70))(sem);
        *out = FLD(igU32, self, 0x30);
    }
    return r;
}

extern "C" igResult fn_8003E770(void* self, igS32 mode) {
    if (!FLD(igU8, self, 0x2C)) {
        FLD(igU8, self, 0x34) = (mode == 1);
        return lbl_802339D8;
    }
    return lbl_802339DC;
}

/* retail fn_8003E7AC: exits the thread when an exit was requested. */
extern "C" void fn_8003E7AC(void* self) {
    if (FLD(igU8, self, 0x35)) {
        OSSetThreadPriority((igU8*)self + 0x38, 0);
        ((void (*)(void*, void*))VF(lbl_80233C80, 0x58))(lbl_80233C80, self);
        FLD(igU8, self, 0x37) = 0;
        void* sem = FLD(void*, self, 0x380);
        ((ResultFn)VF(sem, 0x70))(sem);
        ((igObject*)self)->release();
        OSExitThread(0);
    }
}

extern "C" void fn_8003E854(void* self) {
    if (FLD(igU8, self, 0x35))
        fn_8003E144(self);
    FLD(igU8, self, 0x36) = 1;
}

extern "C" void fn_8003E894(void* self) { FLD(igU8, self, 0x36) = 0; }
