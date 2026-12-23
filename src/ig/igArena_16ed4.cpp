// Engine unit .text 0x80016ED4..0x80017570: empties the fast bins, coalescing
// every chunk with its free neighbours (dlmalloc's malloc_consolidate;
// 1 function). Sets the arena up on first use. Retail name unknown; it keeps
// its fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same coalescing, register allocation differs.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_80010760(igArenaMemoryPool* pool);
extern "C" void fn_8001157C(igArenaMemoryPool* pool, Chunk* p);
extern "C" void fn_80011FA0(igArenaMemoryPool* pool);

extern "C" void fn_80016ED4(igArenaMemoryPool* pool) {
    if (pool->_68 >= 3) {
        ArenaCheckScope check(pool);
    }
    igArenaState* m = pool->_08;
    if (m->_000 != 0) {
        m->_000 &= ~2;
        Chunk* unsorted = ARENA_BIN(m, 1);
        Chunk** bin = &arenaFastBin(m, 0);
        Chunk** last = &arenaFastBin(m, (m->_000 >> 3) - 2);
        for (;;) {
            Chunk* p = *bin;
            if (p) {
                *bin = 0;
                do {
                    if (pool->_68 >= 1)
                        fn_8001157C(pool, p);
                    Chunk* following = chunkFd(p);
                    igU32 size = chunkSize(p);
                    Chunk* next = p + size;
                    igU32 nextSize = chunkSize(next);
                    if (!chunkPrevInUse(p)) {
                        igU32 prevSize = chunkWord(p, -4);
                        p -= prevSize;
                        size += prevSize;
                        arenaUnlink(p);
                    }
                    if (next != ARENA_TOP(m)) {
                        int nextInUse = chunkPrevInUse(next + nextSize);
                        chunkSetPrevInUse(next, 0);
                        if (!nextInUse) {
                            size += nextSize;
                            arenaUnlink(next);
                        }
                        Chunk* first = chunkFd(unsorted);
                        chunkFd(unsorted) = p;
                        chunkBk(first) = p;
                        arenaSetSize(p, size);
                        chunkSetPrevInUse(p, 1);
                        chunkBk(p) = unsorted;
                        chunkFd(p) = first;
                        chunkWord(p + chunkSize(p), -4) = size;
                    } else {
                        size += nextSize;
                        arenaSetSize(p, size);
                        chunkSetPrevInUse(p, 1);
                        ARENA_TOP(m) = p;
                    }
                    p = following;
                } while (p);
            }
            if (bin == last)
                break;
            bin++;
        }
    } else {
        fn_80010760(pool);
        if (pool->_68 >= 2)
            fn_80011FA0(pool);
    }
}
