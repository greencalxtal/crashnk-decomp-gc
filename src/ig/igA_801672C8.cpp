// Engine unit .text 0x801672C8..0x80167398: advance a timestamped accumulator.
// Reads a 64-bit time from a sub-object (virtual slot 0x5C), keeps the delta
// from the previous read, scales it by the fixed-point factor at +0x48 with a
// 64-bit multiply and an arithmetic >> 18, accumulates it at +0x50, then
// notifies two more sub-objects (slot 0x50).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).
// The virtual calls go through a C++ view class (not function pointers):
// that loads the vtable into r12 as retail does and gives the retail
// multiply/shift schedule.

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

// View of the sub-objects' vtable up to slot 0x5C, which returns the
// 64-bit time in r3:r4; slot 0x50 is the no-argument notify.
class ClockVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void* v0x008();
    virtual void* v0x00C();
    virtual void* v0x010();
    virtual void* v0x014();
    virtual void* v0x018();
    virtual void* v0x01C();
    virtual void* v0x020();
    virtual void* v0x024();
    virtual void* v0x028();
    virtual void* v0x02C();
    virtual void* v0x030();
    virtual void* v0x034();
    virtual void* v0x038();
    virtual void* v0x03C();
    virtual void* v0x040();
    virtual void* v0x044();
    virtual void* v0x048();
    virtual void* v0x04C();
    virtual void* v0x050();
    virtual void* v0x054();
    virtual void* v0x058();
    virtual long long v0x05C();
};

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
    ClockVt* timeSource = (ClockVt*)self->p30;
    long long now = timeSource->v0x05C();

    self->delta = now - self->last;
    self->last = now;
    self->acc += (self->delta * (long long)self->scale) >> 18;

    ((ClockVt*)self->p20)->v0x050();
    ((ClockVt*)self->p0C)->v0x050();
}
