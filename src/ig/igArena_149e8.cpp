// Engine unit .text 0x800149E8..0x80014F24: trims one address range of the
// arena (2 functions). Retail names: fn_800149E8 is
// igArenaMemoryPool::trimArenaBlock in its assert strings; both keep their fn_
// symbols. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same checks and walk, register allocation differs.

#include "ig/ig_arena_chunk.h"

class SystemAllocator {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
#undef V
    virtual igU32 pageSize(); /* +0x38 */
};
extern "C" SystemAllocator* lbl_80233B78;

/* The release method sits below the range methods of igArenaPoolRange in the
 * vtable, so it needs its own view of the pool. */
class ReleasePool : public igArenaMemoryPool {
public:
    virtual void v87();                                  /* +0x164 */
    virtual igResult release(igU32 address, igS32 size); /* +0x168 */
};

extern "C" void fn_80014E1C(igResult* out, igArenaMemoryPool* pool, Chunk* start, Chunk* end);

#define F(n) lbl_80232898[n]

#define FAIL(flag, ...)                      \
    do {                                     \
        if (pool->_6C >= 1 && !(flag))       \
            ARENA_REPORT(flag, __VA_ARGS__); \
        out->value = lbl_802339DC.value;     \
        return;                              \
    } while (0)

/* Releases [start, end) when every chunk in it is free. */
extern "C" void fn_800149E8(igResult* out, igArenaPoolRange* pool, igS32 index, Chunk* start,
                            Chunk* end) {
    Chunk* top = ARENA_TOP(pool->_08);
    igU32 high = pool->highAddress();
    igU32 low = pool->lowAddress();
    Chunk* p = start;
    int inUse = 0;
    int atMarker = 0;

    if ((igU32)start < low || (igU32)start > high)
        FAIL(F(0x7E), ARENA_STR(0xDB8), index, start, low, high);
    if ((igU32)end < low || (igU32)end > high)
        FAIL(F(0x7F), ARENA_STR(0xE20), index, end, low, high);
    if (end < start)
        FAIL(F(0x80), ARENA_STR(0xE8C), index, end, start);
    if (!chunkPrevInUse(start))
        FAIL(F(0x81), ARENA_STR(0xEFC));

    if (start != top) {
        while (p < end) {
            igU32 size = chunkSize(p);
            Chunk* next = p + size;
            if (p == top) {
                p = next;
                break;
            }
            if (size < 16) {
                if ((igS32)(end - p) <= 16) {
                    atMarker = 1;
                    break;
                }
                if (chunkPayload(next) < 16 && (igS32)(end - next) <= 32) {
                    atMarker = 1;
                    break;
                }
                goto bad;
            }
            if (chunkPrevInUse(next))
                inUse++;
            if (!(next <= end && next >= p))
                goto bad;
            p = next;
        }
        if (p != end && !atMarker)
            goto bad;
        if (inUse != 0) {
            out->value = lbl_802339DC.value;
            return;
        }
        igResult unlinked;
        fn_80014E1C(&unlinked, pool, start, end);
    }

    if (top >= start && top < end)
        ARENA_TOP(pool->_08) = (Chunk*)pool->_08 + 0x48;

    {
        igU32 page = lbl_80233B78->pageSize();
        igU32 mask = ~(page - 1);
        igU32 first = (igU32)start & mask;
        igU32 last = ((igU32)end + (page - 1)) & mask;
        ((ReleasePool*)pool)->release(first, last - first);
    }
    out->value = lbl_802339D8.value;
    return;
bad:
    FAIL(F(0x82), ARENA_STR(0xF74), p, index, start, end);
}

/* Unlinks every free chunk of [start, end) from the bins. */
extern "C" void fn_80014E1C(igResult* out, igArenaMemoryPool* pool, Chunk* start, Chunk* end) {
    igArenaState* m = pool->_08;
    for (int i = 1; i <= ARENA_BIN_COUNT; i++) {
        Chunk* bin = ARENA_BIN(m, i);
        Chunk* p = chunkBk(bin);
        while (p != bin) {
            if (p >= start && p < end) {
                Chunk* fd = chunkFd(p);
                Chunk* bk = chunkBk(p);
                chunkBk(fd) = bk;
                chunkFd(bk) = fd;
                p = bk;
            } else {
                p = chunkBk(p);
            }
        }
    }
    Chunk* remainder = ARENA_LAST_REMAINDER(m);
    if (remainder && remainder >= start && remainder < end)
        ARENA_LAST_REMAINDER(m) = 0;
    out->value = lbl_802339D8.value;
}
