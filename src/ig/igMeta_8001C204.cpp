// Engine unit .text 0x8001C204..0x8001C2CC: track a new allocation in the pool
// state (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Refuses when a size limit is set, asks the allocator at lbl_80233B78 for the
// block (slot +0x28), adds the size to the 64-bit counter at +0x30 and widens
// the seen address range at +0x80C/+0x810. EQUIVALENT: 88 % match, the only
// difference is the branch layout of the -1 return. The size (r5) is also
// the allocator's second argument: retail leaves it in r5 for the call.

#include "ig/ig_arena.h"

class Allocator {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
#undef V
    virtual void* vf_028(void* arg, igS32 size);
};

extern "C" Allocator* lbl_80233B78;

extern "C" void* fn_8001C204(igArenaMemoryPool* self, void* arg1, igS32 size) {
    if (self->_50 != 0)
        return (void*)-1;
    void* r = lbl_80233B78->vf_028(arg1, size);
    if (r != (void*)-1) {
        self->_30 += size;
        if ((igU32)r < self->_08->_80C)
            self->_08->_80C = (igU32)r;
        if ((igU32)r + size > self->_08->_810)
            self->_08->_810 = (igU32)r + size;
    }
    return r;
}
