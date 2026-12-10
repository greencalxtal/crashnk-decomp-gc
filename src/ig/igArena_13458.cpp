// Engine unit .text 0x80013458..0x80014514: the arena's `sysmalloc` (1
// function). Called by malloc (fn_80014F24) when the top chunk is too small:
// grows the top chunk in place if the system can extend it, otherwise takes a
// new block, retires the old top behind two fence posts, and on failure asks
// the out of memory handler. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same paths and calls; headers are written with masks.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_80011EE0(igArenaMemoryPool* pool, Chunk* p, igU32 need);
extern "C" void fn_80016540(igArenaMemoryPool* pool, void* ptr);
extern "C" void fn_8005256C(int arg, igArenaMemoryPool* pool);
extern "C" void* lbl_80233B78; /* system allocator object */

#define F(n) lbl_80232898[n]
#define NO_ADDRESS 0xFFFFFFFF

#define VCALL(type, object, off) ((type)(*(void***)(object))[(off) / 4])

/* vtable +0x164: extends the arena at `end` (or takes a new block when `end`
 * is 0) by `size` bytes; returns -1 on failure. */
inline igU32 systemGrow(igArenaMemoryPool* pool, Chunk* end, igU32 size) {
    typedef igU32 (*Fn)(igArenaMemoryPool*, Chunk*, igU32);
    return VCALL(Fn, pool, 0x164)(pool, end, size);
}

/* vtable +0x17C */
inline void updateRange(igArenaMemoryPool* pool, Chunk* address, igU32 size) {
    typedef void (*Fn)(igArenaMemoryPool*, Chunk*, igU32);
    VCALL(Fn, pool, 0x17C)(pool, address, size);
}

/* vtable +0x64; nonzero means retry. */
inline igU8 reclaim(igArenaMemoryPool* pool) {
    typedef igU8 (*Fn)(igArenaMemoryPool*);
    return VCALL(Fn, pool, 0x64)(pool);
}

/* vtable +0x50: the out of memory handler; nonzero means retry. */
inline igU8 outOfMemory(igArenaMemoryPool* pool, igU32 request, int kind) {
    typedef igU8 (*Fn)(igArenaMemoryPool*, igU32, int);
    return VCALL(Fn, pool, 0x50)(pool, request, kind);
}

/* _58 is a first reservation size: while the pool is below it, the system is
 * asked for all that is left of it at once. Returns the size to ask for. */
#define ARENA_RESERVE(pool, size, mask, site, message)                         \
    do {                                                                       \
        if ((pool)->_58 != 0) {                                                \
            if ((pool)->_30 + (igS32)(size) < (igU64)(pool)->_58) {            \
                (pool)->_74 = 1;                                               \
                (size) = ~(mask) & (((pool)->_58 - (igU32)(pool)->_28) + (mask)); \
            } else {                                                           \
                if ((pool)->_74 == 0 && ((pool)->_70 & 0x40))                  \
                    ARENA_CHECK(pool, (pool)->_74 == 1, F(site),               \
                                ARENA_STR(message), (pool)->_58,               \
                                (igU32)(pool)->_20);                           \
                (pool)->_74 = 2;                                               \
            }                                                                  \
        }                                                                      \
    } while (0)

/* A chunk of `need` bytes cut for the caller. */
inline void* handOut(igArenaMemoryPool* pool, Chunk* c, igU32 request, igU32 need) {
    arenaSetHeader(c, pool->_64, request, need, 0, 0, 0, 0);
    c[0] |= 0x80;
    if (pool->_68 >= 1)
        fn_80011EE0(pool, c, need);
    return c + chunkHeaderSize(c);
}

/* A 4-byte in-use chunk that stops coalescing at the end of a block. */
inline void fencePost(Chunk* c) {
    arenaSetHeader(c, 0, 0, 4, 0, 0, 0, 0);
    c[0] |= 0x80;
}

extern "C" void* fn_80013458(igArenaPoolRange* pool, igU32 need, igU32 request) {
    char systemInfo[16];
    igArenaState* m = pool->_08;
    igU32 mask = ARENA_FIELD(m, igU32, 0x7DC) - 1;
    int reclaimed = 0;

    if (pool->_74 == 1 && (pool->_70 & 0x40)) {
        ARENA_CHECK(pool, pool->_74 == 1, F(0x78), ARENA_STR(0xC48), pool->_58,
                    (igU32)pool->_20);
        pool->_74 = 2;
    }

    for (;;) {
        Chunk* oldTop = ARENA_TOP(m);
        igU32 oldSize = chunkSize(oldTop);

        if (oldTop == ARENA_BIN(m, 0)) {
            oldSize = 0; /* no block yet */
        } else if (pool->_68 >= 1 && pool->_6C >= 1 && looksLikeChunk(pool, oldTop) &&
                   pool->_6C >= 1 && !F(0x79)) {
            ARENA_REPORT(F(0x79), ARENA_STR(0x6D4), ARENA_STR(0xCA4), oldTop);
        }

        /* Extend the top chunk in place. */
        Chunk* oldEnd = oldTop + oldSize;
        Chunk* newTop = oldTop + need;
        Chunk* end = (Chunk*)(~mask & (igU32)(oldTop + (need + 16 + mask)));
        igU32 grow = end - oldEnd;
        if (pool->_58 != 0) {
            ARENA_RESERVE(pool, grow, mask, 0x7A, 0xCC0);
            if (pool->_74 == 1)
                end = oldEnd + grow;
        }
        if (systemGrow(pool, oldEnd, grow) != NO_ADDRESS) {
            ARENA_TOP(m) = newTop;
            arenaSetHeader(ARENA_TOP(m), pool->_64, 0xFFFFFFFF, end - newTop, 0, 0, 0, 0);
            ARENA_TOP(m)[0] |= 0x80;
            updateRange(pool, oldEnd, grow);
            return handOut(pool, oldTop, request, need);
        }

        /* A separate block. */
        igU32 size = ~mask & (need + mask + 20);
        ARENA_RESERVE(pool, size, mask, 0x7B, 0xD1C);
        igU32 base = systemGrow(pool, 0, size);
        if (base != NO_ADDRESS) {
            Chunk* chunk = (Chunk*)base;
            Chunk* limit = (Chunk*)(base + size);
            if ((base & 7) != 4)
                chunk = (Chunk*)(((base + 4) | 4) & ~3);

            ARENA_TOP(m) = chunk + need;
            arenaSetHeader(ARENA_TOP(m), pool->_64, 0xFFFFFFFF, limit - (chunk + need), 0, 0, 0,
                           0);
            ARENA_TOP(m)[0] |= 0x80;
            updateRange(pool, chunk, limit - chunk);
            handOut(pool, chunk, request, need);

            /* Retire the old top, keeping two fence posts at its end. */
            if (oldSize & 7)
                oldSize &= ~7;
            if (oldSize >= 0x18) {
                igU32 left = oldSize - 8;
                arenaSetSize(oldTop, left);
                fencePost(oldTop + left);
                fencePost(oldTop + oldSize - 4);

                /* free it without trimming */
                igU32 trim = ARENA_FIELD(m, igU32, 0x7C4);
                ARENA_FIELD(m, igU32, 0x7C4) = 0xFFFFFFFF;
                fn_80016540(pool, oldTop + chunkHeaderSize(oldTop));
                ARENA_FIELD(m, igU32, 0x7C4) = trim;
            } else if (oldSize != 0) {
                fencePost(oldTop);
                fencePost(oldTop + 4);
            }
            return chunk + chunkHeaderSize(chunk);
        }

        if (!reclaimed) {
            reclaimed = 1;
            if (reclaim(pool))
                continue;
        }
        if (!outOfMemory(pool, request, 3))
            break;
    }

    if (pool->_70 & 0x80) {
        typedef void (*Fn)(void*, void*);
        VCALL(Fn, lbl_80233B78, 0x48)(lbl_80233B78, systemInfo);
        fn_8005256C(0, pool);
    }
    return 0;
}
