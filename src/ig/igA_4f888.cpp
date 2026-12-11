// Engine unit .text 0x8004F888..0x8004F998: vector helpers of the default
// pool (3 functions, 0x110 bytes). Retail names unknown; they keep their fn_
// symbols. Flags: cflags_engine in configure.py (GC/2.7).
//
// fn_8004F888  push_back: grows the 12-byte vector head by 4 entries through
//              fn_8004B1D4 (realloc) when full, zeroes the new block, stores.
// fn_8004F920  allocate `size` bytes from the current engine pool
//              (lbl_802329D0->_30, virtual slot 0xB4).
// fn_8004F95C  release a block through the same pool (virtual slot 0xE4).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igContext* lbl_802329D0;
void* fn_8004B1D4(void* p, igU32 size);
void* memset(void*, int, unsigned long);

struct PoolVec {
    void* data;  // 0x0
    igS32 count; // 0x4
    igS32 cap;   // 0x8
};

void fn_8004F888(PoolVec* vec, void* item) {
    if (vec->count >= vec->cap) {
        vec->cap += 4;
        vec->data = fn_8004B1D4(vec->data, vec->cap * 4);
        memset((char*)vec->data + (vec->cap - 4) * 4, 0, 0x10);
    }
    ((void**)vec->data)[vec->count++] = item;
}

void* fn_8004F920(int size) {
    return ((igObjectVt*)lbl_802329D0->_30)->v0x0B4((void*)size);
}

void fn_8004F95C(void* p) {
    ((igObjectVt*)lbl_802329D0->_30)->v0x0E4(p);
}
}
