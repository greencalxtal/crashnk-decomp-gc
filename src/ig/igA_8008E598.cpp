// Engine unit .text 0x8008E598..0x8008E640: a vtable call with two by-pointer
// results and a two-member teardown (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"


/* Slot 0x84 of the object's vtable: 31 dummies, then the method (slot n at 8 + 4n). */
class VtView84 {
    IG_MWCC_VT_HEADER();
public:
#define D(n) virtual void d##n();
    D(0) D(1) D(2) D(3) D(4) D(5) D(6) D(7) D(8) D(9) D(10) D(11) D(12) D(13)
    D(14) D(15) D(16) D(17) D(18) D(19) D(20) D(21) D(22) D(23) D(24) D(25)
    D(26) D(27) D(28) D(29) D(30)
#undef D
    virtual void m84(igS32 a, igS32 b, igS32 c, igS32* x, igS32* y, igS32 d, igS32 e);
};

extern "C" void fn_8008E598(void* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    igS32 x = -1;
    igS32 y = -1;
    ((VtView84*)self)->m84(a, b, c, &x, &y, d, 0);
}

struct Owner {
    igU8 _00[0x0C];
    void* p0C;      // 0x0C
    void* p10;      // 0x10
};

/* Slots 0x80 and 0xD8 of the children's vtables (slot n at 8 + 4n). */
class VtTeardown {
    IG_MWCC_VT_HEADER();
public:
#define D(n) virtual void d##n();
    D(0) D(1) D(2) D(3) D(4) D(5) D(6) D(7) D(8) D(9) D(10) D(11) D(12) D(13) D(14)
    D(15) D(16) D(17) D(18) D(19) D(20) D(21) D(22) D(23) D(24) D(25) D(26) D(27) D(28) D(29)
    virtual void m80();
    D(31) D(32) D(33) D(34) D(35) D(36) D(37) D(38) D(39) D(40) D(41) D(42) D(43) D(44) D(45)
    D(46) D(47) D(48) D(49) D(50) D(51)
    virtual void m216();
#undef D
};

extern "C" void fn_8008E5E0(Owner* self) {
    if (self->p0C)
        ((VtTeardown*)self->p0C)->m216();
    if (self->p10)
        ((VtTeardown*)self->p10)->m80();
}
