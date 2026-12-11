// Engine unit .text 0x800B2D50..0x800B2E2C: tears down the graphics object:
// releases the two matrix lists and the eight cached objects, frees the cache
// block and calls the base destructors. Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU32 u32;

struct RefObj {
    void* _00;
    s32 _04;  // reference count
};

struct Self {
    igU8 _00[0x450];
    RefObj* f450;
    RefObj* f454;
    RefObj** f458;  // 8 cached objects
};

extern "C" {
void fn_800B17D4(void* self);
void fn_800E6078(void* self);
void fn_800E168C(void* self);
void fn_800B333C(void* self);
void fn_8005A814(void* self, void* block);
void fn_800DF0DC(void* self);
}

// Unconditional release (the retail code does not test for null here).
static inline void release(RefObj* p) {
    p->_04 -= 1;
    if ((p->_04 & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

extern "C" void fn_800B2D50(Self* self) {
    fn_800B17D4(self);
    fn_800E6078(self);
    fn_800E168C(self);
    fn_800B333C(self);
    release(self->f450);
    release(self->f454);
    for (s32 i = 0; i < 8; i++)
        release(self->f458[i]);
    fn_8005A814(self, self->f458);
    fn_800DF0DC(self);
}
