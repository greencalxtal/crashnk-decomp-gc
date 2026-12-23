// Engine unit .text 0x80010760..0x80010B60: arena set-up (1 function). Empties
// the bins and, when the pool was given a fixed size, turns the whole raw block
// into the top chunk. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same writes; one address of the bin loop is folded differently.

#include "ig/ig_arena_chunk.h"
#include "ig/ig_vtable.h"

#pragma always_inline on

extern "C" char lbl_801EEBA0[];
extern "C" char lbl_801EEBDC[];
extern "C" igU8 lbl_802328D4;
extern "C" igU8 lbl_802328D5;
extern "C" void fn_8006F920();

class SystemAllocator {
public:
    IG_MWCC_VT_HEADER();
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
#undef V
    virtual igU32 vf_038();
};
extern "C" SystemAllocator* lbl_80233B78;

extern "C" void fn_80010760(igArenaMemoryPool* pool) {
    igArenaState* m = pool->_08;
    fn_8006F920();
    for (int i = 1; i <= ARENA_BIN_COUNT; i++) {
        Chunk* bin = ARENA_BIN(m, i);
        chunkFd(bin) = bin;
        chunkBk(bin) = bin;
    }
    ARENA_FIELD(m, igU32, 0x7C8) = 0;
    ARENA_FIELD(m, igU32, 0x7D4) = 0;
    ARENA_FIELD(m, igU32, 0x7CC) = 0x40000;
    ARENA_FIELD(m, igU32, 0x7C4) = 0x40000;
    ARENA_FLAGS(m) |= 1;
    m->_000 = (m->_000 & 3) | 0x48;

    if (pool->_50 != 0) {
        Chunk* memory = (Chunk*)pool->vf_05C();
        ARENA_CHECK(pool, memory != 0, lbl_802328D4, lbl_801EEBA0);
        if (((igU32)memory & 7) != 4) {
            Chunk* old = memory;
            memory = (Chunk*)((((igU32)memory + 7) & ~7) + 4);
            pool->_50 -= memory - old;
        }
        ARENA_CHECK(pool, pool->_50 > 16u, lbl_802328D5, lbl_801EEBDC, 16);

        ARENA_TOP(m) = memory;
        arenaSetHeader(ARENA_TOP(m), pool->_64, 0xFFFFFFFF, (igU32)pool->_50, 0, 0, 0, 0);
        chunkSetPrevInUse(ARENA_TOP(m), 1);
    } else {
        ARENA_TOP(m) = (Chunk*)m + 0x48;
    }
    ARENA_FIELD(m, igU32, 0x7DC) = lbl_80233B78->vf_038();
}
