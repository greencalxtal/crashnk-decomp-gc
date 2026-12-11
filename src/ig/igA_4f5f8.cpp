// Engine unit .text 0x8004F5F8..0x8004F6A8: start-up of the default engine
// memory pool (1 function, 0xB0 bytes). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// It runs from fn_8004FC18 (virtual slot 0x24 of the memory-pool singleton)
// with the pool it just created: the pool's own init slots, then two
// 12-byte vector heads (fn_8004F750) registered in the globals block at
// lbl_802334C0, the pool itself pushed into the first vector, and the pool
// stored as the engine default at +0x20 and +0x24 (lbl_802334E0/E4).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern char lbl_802334C0[];

void* fn_8004F920(int size);
void* fn_8004F750(void* vec);
void fn_8004F888(void* vec, void* item);

/* The globals around the default pool: the two pool pointers and the two
 * vector heads of 12 bytes each. */
struct PoolGlobals {
    igU8 _00[0x20];
    void* pool20;  // 0x20 lbl_802334E0
    void* pool24;  // 0x24 lbl_802334E4
    igU8 _28[4];
    void* vecA;    // 0x2C
    void* vecB;    // 0x30
};
}

extern "C" void fn_8004F5F8(void* pool) {
    igObjectVt0* vt = (igObjectVt0*)pool;
    vt->v0x13C();
    vt->v0x06C();

    PoolGlobals* g = (PoolGlobals*)lbl_802334C0;
    void* a = fn_8004F920(0xC);
    if (a)
        a = fn_8004F750(a);
    g->vecA = a;
    fn_8004F888(a, pool);
    *(igU8*)((char*)pool + 4) = 0;

    void* b = fn_8004F920(0xC);
    if (b)
        b = fn_8004F750(b);
    g->vecB = b;
    g->pool20 = pool;
    g->pool24 = pool;
}
