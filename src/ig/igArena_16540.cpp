// Engine unit .text 0x80016540..0x80016ED4: arena free (1 function). Small
// chunks go to the fast bins; others are coalesced with their free neighbours
// and put in the unsorted bin, or merged into the top chunk. A chunk obtained
// directly from the system is left alone. Retail name unknown; it keeps its
// fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same paths; headers are written with masks.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_80010B60(igArenaMemoryPool* pool, Chunk* p);
extern "C" void fn_80010ECC(igArenaMemoryPool* pool, Chunk* p);
extern "C" void fn_8001157C(igArenaMemoryPool* pool, Chunk* p);
extern "C" int fn_80014514(igArenaMemoryPool* pool, igU32 pad);
extern "C" void fn_80016ED4(igArenaMemoryPool* pool);
extern "C" igU32 fn_8004E494(igArenaMemoryPool* pool);

/* Free chunks at least this big trigger consolidation and a trim. */
#define CONSOLIDATE_SIZE 0x20000

extern "C" void fn_80016540(igArenaMemoryPool* pool, void* memory) {
    if (pool->_68 >= 3) {
        pool->vf_15C();
        pool->vf_15C();
    }
    igArenaState* m = pool->_08;
    if (*(igU8*)lbl_802329D0 != 0)
        pool->_64 = fn_8004E494(pool);
    if (!memory)
        return;

    Chunk* c = (Chunk*)memory - 4;
    if ((c[3] & 1) == 1)
        c = (Chunk*)memory - 12;
    igU32 size = chunkSize(c);
    if (pool->_68 >= 1)
        fn_8001157C(pool, c);

    if (size <= m->_000) {
        m->_000 |= 3;
        Chunk** bin = (Chunk**)((char*)m + 4) + ((size >> 3) - 2);
        chunkFd(c) = *bin;
        *bin = c;
        return;
    }
    if (chunkDirect(c))
        return;

    Chunk* next = c + size;
    m->_000 |= 1;
    igU32 nextSize = chunkSize(next);
    if (!chunkPrevInUse(c)) {
        igU32 prevSize = chunkWord(c, -4);
        c -= prevSize;
        size += prevSize;
        arenaUnlink(c);
    }

    if (next != ARENA_TOP(m)) {
        arenaSetHeader(next, pool->_64, chunkPayload(next), nextSize, 0, 0, 0, 0);
        next[0] &= ~0x80;
        if (!chunkPrevInUse(next + nextSize)) {
            arenaUnlink(next);
            size += nextSize;
        }
        arenaSetHeader(c, pool->_64, 0xFFFFFFFF, size, 0, 0, 0, 0);
        c[0] |= 0x80;
        chunkWord(c + chunkSize(c), -4) = size;

        Chunk* unsorted = ARENA_BIN(m, 0);
        Chunk* first = chunkFd(unsorted);
        chunkBk(c) = unsorted;
        chunkFd(c) = first;
        chunkFd(unsorted) = c;
        chunkBk(first) = c;
        if (pool->_68 >= 1)
            fn_80010ECC(pool, c);
    } else {
        size += nextSize;
        arenaSetHeader(c, pool->_64, 0xFFFFFFFF, size, 0, 0, 0, 0);
        c[0] |= 0x80;
        ARENA_TOP(m) = c;
        if (pool->_68 >= 1)
            fn_80010B60(pool, c);
    }

    if (size >= CONSOLIDATE_SIZE) {
        if (m->_000 & 2)
            fn_80016ED4(pool);
        if (chunkSize(ARENA_TOP(m)) >= ARENA_FIELD(m, igU32, 0x7C4))
            fn_80014514(pool, ARENA_FIELD(m, igU32, 0x7C8));
    }
}
