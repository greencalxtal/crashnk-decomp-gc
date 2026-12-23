// Engine unit .text 0x80014F24..0x80016344: arena malloc (1 function), a
// dlmalloc 2.7 `malloc`: fast bin, small bin, unsorted bin with the last
// remainder, large bin, bin map search, top chunk, and finally the system
// (fn_80013458). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same search order, register allocation differs.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_80011970(igArenaMemoryPool* pool, Chunk* p, igU32 need);
extern "C" void fn_80011EE0(igArenaMemoryPool* pool, Chunk* p, igU32 need);
extern "C" void* fn_80013458(igArenaMemoryPool* pool, igU32 need, igU32 request);
extern "C" void fn_80016344(Chunk* c, igU32 align, igU32 payload, igU32 size, int flag2,
                            int flag4, igU32 direct, igU32 flag40);
extern "C" void fn_80016ED4(igArenaMemoryPool* pool);
extern "C" igU32 fn_8004E494(igArenaMemoryPool* pool);

#define F(n) flags[n]
#undef ARENA_STR
#define ARENA_STR(off) (strings + (off))
#define BIN_MAP_WORD(m, i) ARENA_FIELD(m, igU32, 0x7B4 + (i) * 4)

inline void checkHandedOut(igArenaMemoryPool* pool, Chunk* c, igU32 need) {
    if (pool->_68 >= 1)
        fn_80011EE0(pool, c, need);
}

/* Cuts `c` (size bytes, already unlinked) into a used chunk of `need` bytes and
 * a free remainder, which becomes the only chunk of the unsorted bin. */
inline Chunk* splitChunk(igArenaMemoryPool* pool, Chunk* c, igU32 request, igU32 need,
                         igU32 rest) {
    Chunk* r = c + need;
    fn_80016344(c, pool->_64, request, need, 0, 0, 0, 0);
    chunkSetPrevInUse(c, 1);
    fn_80016344(r, pool->_64, 0xFFFFFFFF, rest, 0, 0, 0, 0);
    chunkSetPrevInUse(r, 1);
    chunkWord(r + chunkSize(r), -4) = rest;

    Chunk* unsorted = ARENA_BIN(pool->_08, 1);
    chunkBk(unsorted) = r;
    chunkFd(unsorted) = r;
    chunkBk(r) = unsorted;
    chunkFd(r) = unsorted;
    return r;
}

extern "C" void* fn_80014F24(igArenaPoolRange* pool, igU32 request) {
    igU8* flags = lbl_80232898;
    char* strings = lbl_801EEB98;
    if (pool->_68 >= 3) {
        ArenaCheckScope check(pool);
    }
    igArenaState* m = pool->_08;
    igU32 need = 0;
    if (*(igU8*)lbl_802329D0 != 0)
        pool->_64 = fn_8004E494(pool);

    if (request >= (igU32)-32) {
        if (!pool->vf_050(request, 1))
            return 0;
    } else {
        int header = headerFor(pool, request);
        need = (request + header + 7) & ~7;
        if (need < 16)
            need = 16;
    }

    if (!(pool->_70 & 0x10)) {
        igU32 maxFast = m->_000;
        igU32 index;
        Chunk* unsorted;

        if (!(maxFast & 1)) {
            if (maxFast == 0)
                fn_80016ED4(pool);
            goto useTop;
        }

        if (need <= maxFast) {
            igU32 slot = (need >> 3) - 2;
            Chunk* p = arenaFastBin(m, slot);
            if (p) {
                arenaFastBin(m, slot) = chunkFd(p);
                arenaSetRequest(p, request, need);
                if (pool->_68 >= 1)
                    fn_80011970(pool, p, need);
                return p + chunkHeaderSize(p);
            }
        }

        if (need < 0x100) {
            index = need >> 3;
            Chunk* bin = ARENA_BIN(m, index);
            Chunk* p = chunkBk(bin);
            if (p != bin) {
                arenaSetRequest(p, request, need);
                Chunk* before = chunkBk(p);
                chunkSetPrevInUse(p + need, 1);
                chunkBk(bin) = before;
                chunkFd(before) = bin;
                checkHandedOut(pool, p, need);
                return p + chunkHeaderSize(p);
            }
        } else {
            index = binIndex(need);
            if (maxFast & 2)
                fn_80016ED4(pool);
        }

        /* Sort the unsorted bin, taking an exact fit or the last remainder. */
        unsorted = ARENA_BIN(m, 1);
        Chunk* victim;
        while ((victim = chunkBk(unsorted)) != unsorted) {
            Chunk* bck = chunkBk(victim);
            igU32 size = chunkSize(victim);

            if (need < 0x100 && bck == unsorted && victim == ARENA_LAST_REMAINDER(m) &&
                size > need + 16) {
                Chunk* r = splitChunk(pool, victim, request, need, size - need);
                ARENA_LAST_REMAINDER(m) = r;
                checkHandedOut(pool, victim, need);
                return victim + chunkHeaderSize(victim);
            }

            chunkBk(unsorted) = bck;
            chunkFd(bck) = unsorted;

            if (size == need) {
                chunkSetPrevInUse(victim + size, 1);
                arenaSetRequest(victim, request, size);
                checkHandedOut(pool, victim, need);
                return victim + chunkHeaderSize(victim);
            }

            igU32 target;
            Chunk* before;
            Chunk* after;
            if (size < 0x100) {
                target = size >> 3;
                before = ARENA_BIN(m, target);
                after = chunkFd(before);
            } else {
                target = binIndex(size);
                before = ARENA_BIN(m, target);
                after = chunkFd(before);
                if (after != before) {
                    /* keep large bins sorted by size */
                    if (size < chunkSize(chunkBk(before))) {
                        after = before;
                        before = chunkBk(before);
                    } else if (size >= 0x100) {
                        while ((size | 1) < chunkSize(after))
                            after = chunkFd(after);
                        before = chunkBk(after);
                    }
                }
            }
            BIN_MAP_WORD(m, (igS32)target >> 5) |= 1 << (target & 31);
            chunkBk(victim) = before;
            chunkFd(victim) = after;
            chunkBk(after) = victim;
            chunkFd(before) = victim;
        }

        /* Best fit in the request's own large bin. */
        if (need >= 0x100) {
            Chunk* bin = ARENA_BIN(m, index);
            for (Chunk* p = chunkBk(bin); p != bin; p = chunkBk(p)) {
                igU32 size = chunkSize(p);
                if (size >= need) {
                    igU32 rest = size - need;
                    arenaUnlink(p);
                    if (rest < 16) {
                        chunkSetPrevInUse(p + size, 1);
                        arenaSetRequest(p, request, size);
                        checkHandedOut(pool, p, size);
                        return p + chunkHeaderSize(p);
                    }
                    splitChunk(pool, p, request, need, rest);
                    checkHandedOut(pool, p, need);
                    return p + chunkHeaderSize(p);
                }
            }
        }

        /* Smallest chunk of the following bins, found through the bin map. */
        index++;
        {
            igU32 block = index >> 5;
            igU32 map = BIN_MAP_WORD(m, block);
            Chunk* bin = ARENA_BIN(m, index);
            igU32 bit = 1 << (index & 31);
            igU32 base = index & ~31;

            for (;;) {
                if (bit > map || bit == 0) {
                    do {
                        block++;
                        base += 32;
                        if (block >= 3)
                            goto useTop;
                        map = BIN_MAP_WORD(m, block);
                    } while (map == 0);
                    bit = 1;
                    bin = ARENA_BIN(m, base);
                }
                while (!(bit & map)) {
                    bit <<= 1;
                    bin += 20;
                    ARENA_CHECK(pool, bit != 0, F(0x83), ARENA_STR(0x5F8), ARENA_STR(0x1014));
                }
                Chunk* p = chunkBk(bin);
                if (p == bin) {
                    map &= ~bit;
                    BIN_MAP_WORD(m, block) = map;
                    bit <<= 1;
                    bin += 20;
                    continue;
                }
                igU32 size = chunkSize(p);
                ARENA_CHECK(pool, size >= need, F(0x84), ARENA_STR(0x144), p, ARENA_STR(0x1038));
                igU32 rest = size - need;
                Chunk* before = chunkBk(p);
                chunkBk(bin) = before;
                chunkFd(before) = bin;
                if (rest < 16) {
                    chunkSetPrevInUse(p + size, 1);
                    arenaSetRequest(p, request, size);
                    checkHandedOut(pool, p, size);
                    return p + chunkHeaderSize(p);
                }
                Chunk* r = splitChunk(pool, p, request, need, rest);
                if (need < 0x100)
                    ARENA_LAST_REMAINDER(m) = r;
                checkHandedOut(pool, p, need);
                return p + chunkHeaderSize(p);
            }
        }
    }

useTop: {
    Chunk* top = ARENA_TOP(m);
    igU32 size = chunkSize(top);
    if (size >= need + 16) {
        ARENA_CHECK(pool, looksLikeChunk(pool, ARENA_TOP(m)), F(0x85), ARENA_STR(0x6D4),
                    ARENA_STR(0x1058));
        Chunk* rest = top + need;
        ARENA_TOP(m) = rest;
        fn_80016344(top, pool->_64, request, need, 0, 0, 0, 0);
        chunkSetPrevInUse(top, 1);
        fn_80016344(rest, pool->_64, 0xFFFFFFFF, size - need, 0, 0, 0, 0);
        chunkSetPrevInUse(top + need, 1);
        checkHandedOut(pool, top, need);
        return top + chunkHeaderSize(top);
    }
}
    return fn_80013458(pool, need, request);
}
