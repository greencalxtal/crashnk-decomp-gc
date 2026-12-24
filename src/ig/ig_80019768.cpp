// Engine unit .text 0x80019768..0x800199AC: igArenaMemoryPool vtable +0x7C
// (vf_07C). Sets or clears the lock bit (_70 bit 3); when the flag is 1 it
// takes the pool lock object from the global lock owner and holds it in _10,
// when the flag is 0 it drops the lock. Retail name unknown: keeps its fn_
// symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"

extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_8006666C(void* arg);

// igPoolLock::vf_050 and vf_054 return igResult by hidden pointer in retail
// (the header declares them void), so they are called by their retail slot.
// shortcut: raw slot offset is the GC vtable layout, the PORT vtable shifts
// by two dummies; upgrade with the igPoolLock declarations once they are fixed.
typedef igResult (*LockSlotFn)(igPoolLock* self);

template <int OFF>
static inline igResult callLockSlot(igPoolLock* lock) {
    return ((LockSlotFn)((void**)*(void**)lock)[OFF / 4])(lock);
}

extern "C" igResult fn_80019768(igArenaMemoryPool* self, igU8 flag) {
    if (flag)
        self->_70 |= 8;
    else
        self->_70 &= ~(igU32)8;

    if (flag == 0) {
        igPoolLock* old = self->_10;
        if (old)
            old->addRef();
        if (self->_10)
            self->_10->release();
        self->_10 = 0;
        if (old) {
            old->vf_078(1);
            callLockSlot<0x54>(old);
        }
        if (self->_10)
            self->_10->release();
        self->_10 = 0;
        if (old)
            old->release();
    } else if (flag == 1) {
        if (self->_10 == 0) {
            igPoolLock* q = (igPoolLock*)fn_8006666C(fn_8005A8B4(self));
            if (q)
                q->addRef();
            if (q)
                q->release();
            callLockSlot<0x50>(q);
            igPoolLock* held = q;
            if (held)
                held->addRef();
            if (self->_10)
                self->_10->release();
            self->_10 = held;
            if (q)
                q->release();
        }
    }
    return lbl_802339D8;
}
