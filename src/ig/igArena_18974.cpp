// Engine unit .text 0x80018974..0x800194D0: the arena's `memalign` (1
// function), as in dlmalloc 2.7: over-allocates with malloc (fn_80014F24),
// frees the leading space up to the first aligned address, then frees the
// tail. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same paths and calls; headers are written with masks.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_8001157C(igArenaMemoryPool* pool, Chunk* p);
extern "C" void* fn_80014F24(igArenaMemoryPool* pool, igU32 request);
extern "C" void fn_80016540(igArenaMemoryPool* pool, void* ptr);
extern "C" igU32 fn_8004E494(igArenaMemoryPool* pool);

#define F(n) lbl_80232898[n]

/* vtable +0x50: the out of memory handler; nonzero means retry. */
inline igU8 outOfMemory(igArenaMemoryPool* pool, igU32 request, int kind) {
    typedef igU8 (*Handler)(igArenaMemoryPool*, igU32, int);
    return ((Handler)(*(void***)pool)[0x50 / 4])(pool, request, kind);
}

inline int memalignHeader(igArenaMemoryPool* pool, igU32 request) {
    return (request >= 0x100000 || (pool->_64 >> 1) >= 32) ? 12 : 4;
}

extern "C" void* fn_80018974(igArenaMemoryPool* pool, igU32 alignment, igU32 request) {
    if (pool->_68 >= 3) {
        pool->vf_15C();
        pool->vf_15C();
    }
    igU32 need = 0;
    if (*(igU8*)lbl_802329D0 != 0)
        pool->_64 = fn_8004E494(pool);

    if (alignment <= 8)
        return fn_80014F24(pool, request);
    if (alignment < 16)
        alignment = 16;
    if (alignment & (alignment - 1)) {
        igU32 power = 16;
        while (power < alignment)
            power *= 2;
        alignment = power;
    }

    if (request >= (igU32)-32) {
        if (!outOfMemory(pool, request, 1))
            return 0;
    } else {
        need = (request + (memalignHeader(pool, request) + 7)) & ~7;
        if (need < 16)
            need = 16;
    }

    Chunk* memory = (Chunk*)fn_80014F24(pool, need + (alignment + 16));
    if (!memory)
        return 0;
    Chunk* chunk = memory - 4;
    if ((memory[-1] & 1) == 1)
        chunk = memory - 12;

    if ((igU32)memory % alignment != 0) {
        igU32 header = memalignHeader(pool, request);
        Chunk* aligned =
            (Chunk*)((-alignment & (igU32)(memory + alignment - 1)) - header);
        if ((igU32)(aligned - chunk) < 16)
            aligned += alignment;
        igU32 lead = aligned - chunk;
        igU32 rest = chunkSize(chunk) - lead;

        if (chunkDirect(chunk)) {
            /* a block of its own: only move the header forward */
            chunkWord(aligned, -4) = lead + chunkWord(chunk, -4);
            arenaSetHeader(aligned, pool->_64, 0xFFFFFFFF, rest, 0, 0, 1, 0);
            aligned[0] &= ~0x80;
            return aligned + chunkHeaderSize(aligned);
        }

        arenaSetHeader(aligned, pool->_64, 0xFFFFFFFF, rest, 0, 0, 0, 0);
        aligned[0] |= 0x80;
        aligned[rest] |= 0x80;

        int prevInUse = chunkPrevInUse(chunk);
        arenaSetHeader(chunk, pool->_64, 0xFFFFFFFF, lead, 0, 0, 0, 0);
        chunk[0] = (chunk[0] & ~0x80) | ((prevInUse << 7) & 0x80);
        fn_80016540(pool, chunk + chunkHeaderSize(chunk));
        chunk = aligned;

        ARENA_CHECK(pool,
                    rest >= need &&
                        (igU32)(aligned + chunkHeaderSize(aligned)) % alignment == 0,
                    F(0x89), ARENA_STR(0x144), aligned, ARENA_STR(0x10B0));
    }

    /* Give back the tail. */
    if (!chunkDirect(chunk)) {
        igU32 size = chunkSize(chunk);
        if (size >= need + 16) {
            Chunk* tail = chunk + need;
            arenaSetHeader(tail, pool->_64, 0xFFFFFFFF, size - need, 0, 0, 0, 0);
            tail[0] |= 0x80;
            arenaSetRequest(chunk, request, need);
            fn_80016540(pool, tail + chunkHeaderSize(tail));
        } else {
            arenaSetRequest(chunk, request, size);
        }
    }

    if (pool->_68 >= 1)
        fn_8001157C(pool, chunk);
    return chunk + chunkHeaderSize(chunk);
}
