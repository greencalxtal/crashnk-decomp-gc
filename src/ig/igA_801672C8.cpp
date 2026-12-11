// Engine unit .text 0x801672C8..0x80167398: advance a timestamped accumulator.
// Reads a 64-bit time from a sub-object (virtual slot 0x5C), keeps the delta
// from the previous read, scales it by the fixed-point factor at +0x48 with a
// 64-bit multiply and an arithmetic >> 18, accumulates it at +0x50, then
// notifies two more sub-objects (slot 0x50).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the 64-bit delta, the
// multiply/shift and the two virtual calls are the retail ones; retail splits
// the multiply into mulhwu/mullw/rlwimi words, mwcc emits its own 64-bit
// sequence.

#include "ig/ig_object.h"

typedef long long (*FnLL)(void*);
typedef void (*FnV)(void*);

#define VT(obj) (*(void***)(obj))

struct Clock {
    igU8 _00[0x0C];
    void* p0C;  // 0x0C
    igU8 _10[0x10];
    void* p20;  // 0x20
    igU8 _24[0x0C];
    void* p30;  // 0x30
    igU8 _34[4];
    long long last;  // 0x38
    long long delta; // 0x40
    igS32 scale;     // 0x48
    igU8 _4C[4];
    long long acc;  // 0x50
};

extern "C" void fn_801672C8(Clock* self) {
    void* timeSource = self->p30;
    long long now = ((FnLL)VT(timeSource)[0x5C / 4])(timeSource);

    self->delta = now - self->last;
    self->last = now;
    self->acc += (self->delta * (long long)self->scale) >> 18;

    void* a = self->p20;
    ((FnV)VT(a)[0x50 / 4])(a);
    void* b = self->p0C;
    ((FnV)VT(b)[0x50 / 4])(b);
}
