// Engine unit .text 0x8004F750..0x8004F7CC: vector-head constructor
// (1 function, 0x7C bytes). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The head is 12 bytes (data, count, capacity). It starts with 0x40 entries
// allocated from the current engine pool (lbl_802329D0->_30, virtual slot
// 0xB4) and zeroes them.
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igContext* lbl_802329D0;
void* memset(void*, int, unsigned long);

struct PoolVec {
    void* data;  // 0x0
    igS32 count; // 0x4
    igS32 cap;   // 0x8
};

PoolVec* fn_8004F750(PoolVec* vec) {
    vec->cap = 0x40;
    vec->count = 0;
    vec->data = ((igObjectVt*)lbl_802329D0->_30)->v0x0B4((void*)(vec->cap * 4));
    memset(vec->data, 0, vec->cap * 4);
    return vec;
}
}
