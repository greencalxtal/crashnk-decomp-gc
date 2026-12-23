// Engine unit .text 0x8003DC14..0x8003DD60: memory pool static initialiser, thread entry and thread compare.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_80233074[];
extern char lbl_80233068[];
void* fn_8003D9A4(void* self); /* returns self */
void fn_8003D9E0();
void __register_global_object(void*, void*, void*);
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
igS32 OSDisableScheduler();
igS32 OSEnableScheduler();
int memcmp(const void* a, const void* b, unsigned long n);
}

class Semaphore : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual igResult signal(); /* +0x70 */
};

/* Thread object: only the members read here are named. */
class Thread : public igObject {
public:
    igU8 _08[0x1C - 0x08];
    void* _1C;                 /* argument of the entry function */
    igU8 _20[0x28 - 0x20];
    void* (*_28)(void* arg);   /* entry function */
    igU8 _2C[0x30 - 0x2C];
    void* _30;                 /* its result */
    igU8 _34[0x37 - 0x34];
    igU8 _37;                  /* running */
    igU8 _38[0x350 - 0x38];
    void* _350;                /* external OSThread, 0 to use the one at +0x38 */
    igU8 _354[0x380 - 0x354];
    Semaphore* _380;
};

class ThreadManager : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual void remove(Thread* thread); /* +0x58 */
};
extern "C" ThreadManager* lbl_80233C80;

extern "C" void fn_8003DC14() {
    __register_global_object(fn_8003D9A4(lbl_80233074), (void*)fn_8003D9E0, lbl_80233068);
}

extern "C" int fn_8003DC50(Thread* self) {
    self->_30 = self->_28(self->_1C);
    igU8 enabled = OSDisableInterrupts() != 0;
    OSDisableScheduler();
    lbl_80233C80->remove(self);
    self->_37 = 0;
    self->_380->signal();
    self->release();
    OSEnableScheduler();
    OSRestoreInterrupts(enabled);
    return 0;
}

extern "C" bool fn_8003DD18(Thread* self, Thread* other) {
    const void* thread = self->_350 ? self->_350 : (void*)self->_38;
    return memcmp(thread, other->_38, 0x318) == 0;
}
