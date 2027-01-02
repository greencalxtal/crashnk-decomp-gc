// Engine unit .text 0x800951D0..0x80095264: resets a state holder: calls a
// virtual slot on its object, releases it and clears the cached index
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

struct Holder {
    igU8 _00[0x0C];
    igS32 state0C;    // 0x0C
    igU8 _10[4];
    igS32 index14;    // 0x14
    igU8 _18[0x40 - 0x18];
    igObject* obj40;  // 0x40
};

// Vtable at +0: 42 dummies (0x08..0xAC), slot 0xB0 is the teardown (this only).
#define D(n) virtual void d##n();
struct VB0 {
    IG_MWCC_VT_HEADER();
    D(00) D(01) D(02) D(03) D(04) D(05) D(06) D(07) D(08) D(09)
    D(10) D(11) D(12) D(13) D(14) D(15) D(16) D(17) D(18) D(19)
    D(20) D(21) D(22) D(23) D(24) D(25) D(26) D(27) D(28) D(29)
    D(30) D(31) D(32) D(33) D(34) D(35) D(36) D(37) D(38) D(39)
    D(40) D(41)
    virtual void slotB0();
};
#undef D

extern "C" void fn_800951D0(Holder* self) {
    if (self->state0C != 2) {
        if (self->obj40 != 0 && self->index14 >= 0)
            ((VB0*)self->obj40)->slotB0();
        if (self->obj40 != 0)
            self->obj40->release();
        self->obj40 = 0;
        self->index14 = -1;
    }
}
