// ig unit .text 0x8004878C-0x80048AB0
// Engine unit: class field setup, then the malloc pool's field reset, lock
// object creation/destruction and size setter.
#include "ig/ig_twins.h"
#include "ig/ig_malloc_pool.h"

extern "C" {
extern igMetaObject* lbl_80233400;
extern char lbl_801F8098[];
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igS32 fn_80056B18(igMetaObject* meta);
void fn_8001F2FC(void* field, igS32 n);
igMetaObject* fn_8003D008();
void* fn_8005A8B4(void* self);
igObject* fn_8006666C(void* arg);
}

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8004878C() {
    igMetaObject* meta = lbl_80233400;
    char* base = lbl_801F8098;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0xC, 4);
    fn_8001F2FC(fn_80056674(meta, n + 3), 1);
    fn_80056738(meta, base + 0x50, base + 0x60, base + 0x70, n);
    *(void**)((igU8*)lbl_80233400 + 0x3C) = (void*)fn_8003D008;
}

extern "C" void fn_80048830(igMallocPool* self) {
    self->used = 0;
    self->total = 0;
    self->peakUsed = 0;
    self->peakTotal = 0;
    self->allocCount = 0;
    self->freeCount = 0;
    self->peakLive = 0;
    self->_38 = 0;
    self->usable = 1;
}

/* mode 0 destroys the pool's lock object, mode 1 creates it. */
extern "C" void fn_80048874(igResult* out, igMallocPool* self, igU8 mode) {
    switch (mode) {
    case 0: {
        igRef<igObject> ref(self->lock);
        if (self->lock)
            self->lock->release();
        self->lock = 0;
        if (ref._p) {
            ((igResult (*)(igObject*, igS32))VFN(ref._p, 0x78))(ref._p, 1);
            ((igResult (*)(igObject*))VFN(ref._p, 0x54))(ref._p);
        }
        if (self->lock)
            self->lock->release();
        self->lock = 0;
        break;
    }
    case 1: {
        if (self->lock) {
            *out = lbl_802339D8;
            return;
        }
        igRef<igObject> ref(fn_8006666C(fn_8005A8B4(self)));
        if (ref._p)
            ref._p->release(); /* the factory's own reference */
        ((igResult (*)(igObject*))VFN(ref._p, 0x50))(ref._p);
        igObject* object = ref._p;
        if (object)
            object->addRef();
        if (self->lock)
            self->lock->release();
        self->lock = object;
        break;
    }
    }
    *out = lbl_802339D8;
}

extern "C" void fn_80048A98(igResult* out, igMallocPool* self, igU64 value) {
    self->_38 = value;
    *out = lbl_802339D8;
}
