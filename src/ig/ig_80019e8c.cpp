// Engine unit .text 0x80019E8C..0x8001A608: igArenaMemoryPool allocates
// `count` blocks at once (1 function). They share one page: its total size,
// then for every block a pair of half-words (offset back to the first pair,
// blocks in use; the count is kept in the first pair only) and a chunk marked
// flag4. Pools with an alignment above 8 use the aligned version (+0xD8).
// Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

#define IG_ARENA_TAIL_SENTINEL 0xBBBBBBBFu

extern "C" {
extern char lbl_801EFCE4[];
extern char lbl_801EFD48[];
extern igU8 lbl_80232930; // "ignore this assert" flags
extern igU8 lbl_80232931;
igU32 fn_8004E494(igArenaMemoryPool* pool); // alignment tag
}

// Builds the chunk of one block at `p` and moves `p` past it. Retail adds the
// debug prefix twice: `request` already contains it.
static inline void placeBlock(igArenaMemoryPool* pool, Chunk*& p, igU32 request, int prefix,
                              void** out) {
    Chunk* c = p;
    arenaSetHeader(c, fn_8004E494(pool), request, 0, 0, 1, 0, 0);
    *out = c + chunkHeaderSize(c);
    p += chunkSize(c);
    if (prefix) {
        ((igU32*)*out)[1] = IG_ARENA_HEAD_SENTINEL;
        ((igU32*)*out)[0] = 8;
        *out = (igU32*)*out + 2;
        *(igU32*)(c + chunkSize(c) - 4) = IG_ARENA_TAIL_SENTINEL;
        p += prefix;
    }
}

extern "C" igResult fn_80019E8C(igArenaMemoryPool* pool, igU16 count, igU32* sizes, void** out) {
    igU32 i;
    igU32 align = fn_8004E494(pool);
    int prefix = 0;
    if (pool->_70 & 1)
        prefix = 12;

    if (pool->_5C > 8) {
        igU16* aligns = (igU16*)pool->vf_0B4(count * 2);
        for (i = 0; i < count; i++)
            aligns[i] = pool->_5C;
        igResult result = pool->vf_0D8(count, sizes, out, aligns);
        pool->vf_0E4(aligns);
        return result;
    }

    igU32 total = prefix + 4;
    for (i = 0; i < count; i++) {
        igU32 request = prefix + sizes[i];
        igU32 header;
        if (request >= 0x100000 || (align >> 1) >= 32)
            header = 12;
        else
            header = 4;
        igU32 size = ((header + 3) + request) & ~3;
        if (size < 4)
            size = 4;
        total += (size + 15) & ~7;
    }

    igU8* page = 0;
    for (;;) {
        if (!(pool->_20 + total > pool->_48)) {
            page = (igU8*)pool->vf_0B4(total);
            if (page) {
                Chunk* p = page + 12;
                igU8* first = page + 8;
                pool->_3C += count;
                *(igU32*)(page + 4) = total;
                *(igU16*)(page + 8) = 0;
                *(igU16*)(page + 10) = count;
                page += 4;
                placeBlock(pool, p, sizes[0] + prefix, prefix, &out[0]);
                for (igU32 n = 1; n < count; n++) {
                    if ((igU32)p & 7)
                        p += 4;
                    *(igU16*)p = p - first;
                    *(igU16*)(p + 2) = 0;
                    p += 4;
                    placeBlock(pool, p, prefix + sizes[n], prefix, &out[n]);
                }
            }
            break;
        }
        if (pool->vf_050(total, 1))
            continue;
        if (pool->_70 & 0x20) {
            // retail reports only if the limit holds the request after all
            ARENA_CHECK(pool, !(pool->_20 + total > pool->_48), lbl_80232930, lbl_801EFCE4,
                        (igU32)pool->_48, (igU32)pool->_20);
        } else if (pool->_6C >= 3 && !lbl_80232931) {
            // retail passes the size table itself where the text expects a size
            ARENA_REPORT(lbl_80232931, lbl_801EFD48, pool->_64, sizes, (igU32)pool->_20,
                         (igU32)pool->_48);
        }
        break;
    }

    if (page == 0) {
        for (i = 0; i < count; i++)
            out[i] = 0;
        return lbl_802339DC;
    }
    return lbl_802339D8;
}
