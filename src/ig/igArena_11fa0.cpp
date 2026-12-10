// Engine unit .text 0x80011FA0..0x80012C60: checks the whole arena state: the
// fast bins, the regular bins and the top chunk (dlmalloc's
// do_check_malloc_state; the assert strings call it
// "igArenaDoCheckMallocState"). 1 function; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same checks in the same order with the same report arguments.

#include "ig/ig_arena_chunk.h"

extern "C" void fn_80010B60(igArenaPoolRange* pool, Chunk* p);
extern "C" void fn_80010ECC(igArenaPoolRange* pool, Chunk* p);
extern "C" void fn_8001157C(igArenaPoolRange* pool, Chunk* p);

#define F(n) lbl_80232898[n]

#define FAST_BIN(m, i) ARENA_FIELD(m, Chunk*, 4 + (i) * 4)
#define BIN_MAP(m, i) ARENA_FIELD(m, igU32, 0x7B4 + ((i) >> 5) * 4)

/* A pointer that carries this pool's alignment tag and whose payload ends
 * inside the arena. */
inline int looksLikeChunk(igArenaPoolRange* pool, Chunk* p) {
    if ((igU32)p < pool->lowAddress())
        return 0;
    if ((igU32)p >= pool->highAddress())
        return 0;
    igU32 b = p[3];
    igU32 tag;
    if (!(b & 1))
        tag = (b >> 2) & 0x3E;
    else
        tag = (((b >> 3) & 0x1F) + ((chunkWord(p, 8) >> 3) & 0x1FFE0)) * 2;
    if (pool->_64 != tag)
        return 0;
    igU32 payload = (chunkWord(p, 0) >> 8) & 0xFFFFF;
    if (b & 1)
        payload += ((igU32)chunkHalf(p, 8) << 16) & 0xFFF00000;
    if (payload >= 0x20000000)
        return 0;
    return (igU32)(p + payload) <= pool->highAddress();
}

/* dlmalloc's largebin_index with 8-byte small bins. */
inline igU32 binIndex(igU32 size) {
    if (size < 0x100)
        return size >> 3;
    igU32 x = size >> 8;
    if (x >= 0x10000)
        return ARENA_BIN_COUNT;
    igU32 m = ((x - 0x100) >> 16) & 8;
    x <<= m;
    igU32 n = ((x - 0x1000) >> 16) & 4;
    x <<= n;
    igU32 k = ((x - 0x4000) >> 16) & 2;
    x <<= k;
    igU32 log = (13 - (m + n + k)) + ((x >> 14) & ~(x >> 15));
    return log * 4 + ((size >> (log + 6)) & 3) + 32;
}

extern "C" void fn_80011FA0(igArenaPoolRange* pool) {
    igArenaState* m = pool->_08;
    igU32 fastTotal = 0;

    ARENA_CHECK(pool, 1, F(0x61), ARENA_STR(0x590));
    ARENA_CHECK(pool, 1, F(0x62), ARENA_STR(0x5B8));

    if (ARENA_TOP(m) == 0 || ARENA_TOP(m) == (Chunk*)m + 0x48)
        return;

    ARENA_CHECK(pool, !(ARENA_FIELD(m, igU32, 0x7DC) & (ARENA_FIELD(m, igU32, 0x7DC) - 1)),
                F(0x63), ARENA_STR(0x5F8), ARENA_STR(0x610));
    ARENA_CHECK(pool, (m->_000 & ~3) <= 0x58, F(0x64), ARENA_STR(0x5F8), ARENA_STR(0x644));

    igU32 maxFast = (m->_000 >> 3) - 2;
    for (igU32 i = 0; i < 10; i++) {
        Chunk* p = FAST_BIN(m, i);
        if (i > maxFast)
            ARENA_CHECK(pool, p == 0, F(0x65), ARENA_STR(0x5F8), ARENA_STR(0x680));
        if (p && pool->_68 >= 1 && pool->_6C >= 1) {
            if (looksLikeChunk(pool, p) && pool->_6C >= 1 && !F(0x66))
                ARENA_REPORT(F(0x66), ARENA_STR(0x6D4), ARENA_STR(0x714), p);
        }
        while (p) {
            fn_8001157C(pool, p);
            fastTotal += chunkSize(p);
            ARENA_CHECK(pool, i == (chunkSize(p) >> 3) - 2, F(0x67), ARENA_STR(0x144), p,
                        ARENA_STR(0x734));
            Chunk* next = chunkFd(p);
            if (next && pool->_68 >= 1 && pool->_6C >= 1) {
                if (looksLikeChunk(pool, next) && pool->_6C >= 1 && !F(0x68))
                    ARENA_REPORT(F(0x68), ARENA_STR(0x144), p, ARENA_STR(0x77C));
            }
            p = next;
        }
    }

    if (fastTotal != 0) {
        ARENA_CHECK(pool, m->_000 & 2, F(0x69), ARENA_STR(0x5F8), ARENA_STR(0x7A8));
    } else if (!(m->_000 & 2)) {
        ARENA_CHECK(pool, fastTotal == 0, F(0x6A), ARENA_STR(0x5F8), ARENA_STR(0x7E8));
    }

    /* Bin 1 is the unsorted bin; bins 2..95 hold sorted sizes. */
    for (igU32 b = 1; b < 96; b++) {
        Chunk* bin = ARENA_BIN(m, b - 1);
        if (b >= 2) {
            igU32 used = BIN_MAP(m, b) & (1 << (b & 31));
            int empty = chunkBk(bin) == bin;
            if (!used) {
                ARENA_CHECK(pool, empty, F(0x6B), ARENA_STR(0x5F8), ARENA_STR(0x82C));
            } else if (!empty) {
                ARENA_CHECK(pool, used != 0, F(0x6C), ARENA_STR(0x5F8), ARENA_STR(0x86C));
            }
        }
        for (Chunk* p = chunkBk(bin); p != bin; p = chunkBk(p)) {
            fn_80010ECC(pool, p);
            igU32 size = chunkSize(p);
            if (b >= 2) {
                igU32 index = binIndex(size);
                ARENA_CHECK(pool, index == b, F(0x6D), ARENA_STR(0x144), p, ARENA_STR(0x8B4));
                if (size >= 0x100) {
                    ARENA_CHECK(pool,
                                chunkBk(p) == bin || chunkSize(chunkBk(p)) >= chunkSize(p),
                                F(0x6E), ARENA_STR(0x144), p, ARENA_STR(0x8F8));
                }
            }
            /* the in-use chunks that follow */
            Chunk* q = p + chunkSize(p);
            while (q != ARENA_TOP(m) && chunkPrevInUse(q + chunkSize(q)) && chunkSize(q) >= 16) {
                fn_8001157C(pool, q);
                q += chunkSize(q);
            }
        }
    }
    if (pool->_68 >= 1)
        fn_80010B60(pool, ARENA_TOP(m));
}
