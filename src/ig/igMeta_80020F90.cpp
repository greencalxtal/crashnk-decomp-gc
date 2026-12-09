// Engine unit .text 0x80020F90..0x80020FFC: fill the buffer with one value
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Same class as igMeta_80020F3C.cpp; the loop keeps an explicitly incremented
// pointer next to the index (retail increments the index first).

#include "ig/ig_object.h"

class Self : public igObject {
public:
    char _08[0x18];
    void* _20;
    char _24[0x10];
    igS32 _34;
#define V(n) virtual void v##n(int);
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
#undef V
    virtual void vf_080(int);
};

extern "C" void fn_80020F90(Self* self, igU8 value) {
    self->vf_080(0);
    igU8* p = (igU8*)self->_20;
    igS32 i = 0;
    while (i < self->_34) {
        *p = value;
        i++;
        p++;
    }
}
