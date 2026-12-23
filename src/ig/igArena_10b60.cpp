// Engine unit .text 0x80010B60..0x80011FA0: arena chunk consistency checks
// (5 functions). Retail names unknown; they keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The checks only run when the pool's check level (+0x68) is raised. Several
// of them report when the condition they name holds ("below used address
// range" reports an address above the start): this is what retail does.
//
// EQUIVALENT: same checks in the same order with the same report arguments.

#include "ig/ig_arena_chunk.h"

extern "C" igU8 lbl_802328F8;    /* lbl_80232898 + 0x60 */
extern "C" char lbl_801EECDC[]; /* lbl_801EEB98 + 0x144 */
extern "C" char lbl_801EF110[]; /* lbl_801EEB98 + 0x578 */

#define F(n) flags[n]
#undef ARENA_STR
#define ARENA_STR(off) (strings + (off))

/* Any chunk: inside the arena (or the top chunk, or a direct one). */
extern "C" void fn_80010B60(igArenaPoolRange* pool, Chunk* p) {
    igU8* flags = lbl_80232898;
    char* strings = lbl_801EEB98;
    igArenaState* m = pool->_08;
    igU32 size = chunkSize(p);
    igU32 high = pool->highAddress();
    igU32 low = pool->lowAddress();
    if (!chunkDirect(p)) {
        if (p != ARENA_TOP(m)) {
            if (ARENA_FLAGS(m) & 1) {
                ARENA_CHECK(pool, (igU32)p >= low, F(0x44), ARENA_STR(0xA4), p,
                            ARENA_STR(0xE8), low);
                ARENA_CHECK(pool, (igU32)(p + size) <= high, F(0x45), ARENA_STR(0xA4), p,
                            ARENA_STR(0x108), ARENA_TOP(m));
            }
        } else {
            ARENA_CHECK(pool, size >= 16, F(0x46), ARENA_STR(0xA4), p, ARENA_STR(0x128), 16);
            ARENA_CHECK(pool, chunkPrevInUse(p), F(0x47), ARENA_STR(0x144), p, ARENA_STR(0x180));
        }
    } else {
        ARENA_CHECK(pool, !chunkDirect(p), F(0x48), ARENA_STR(0x144), p, ARENA_STR(0x198));
    }
}

/* A chunk that must be free. */
extern "C" void fn_80010ECC(igArenaPoolRange* pool, Chunk* p) {
    igU8* flags = lbl_80232898;
    char* strings = lbl_801EEB98;
    igArenaState* m = pool->_08;
    igU32 size = chunkSize(p);
    Chunk* next = p + size;
    fn_80010B60(pool, p);

    ARENA_CHECK(pool, !chunkPrevInUse(p + chunkSize(p)), F(0x49), ARENA_STR(0x144), p,
                ARENA_STR(0x1B0));
    ARENA_CHECK(pool, !chunkDirect(p), F(0x4A), ARENA_STR(0x144), p, ARENA_STR(0x1E8));
    if (size >= 16) {
        ARENA_CHECK(pool, !(size & 7), F(0x4B), ARENA_STR(0xA4), p, ARENA_STR(0x200), size);
        ARENA_CHECK(pool, !((igU32)(p + chunkHeaderSize(p)) & 7), F(0x4C), ARENA_STR(0x144), p,
                    ARENA_STR(0x220));
        ARENA_CHECK(pool, size == chunkWord(p + size, -4), F(0x4D), ARENA_STR(0xA4), p,
                    ARENA_STR(0x250), size);
        ARENA_CHECK(pool, chunkPrevInUse(p), F(0x4E), ARENA_STR(0x144), p, ARENA_STR(0x288));
        ARENA_CHECK(pool, next == ARENA_TOP(m) || chunkPrevInUse(next + chunkSize(next)),
                    F(0x4F), ARENA_STR(0x144), p, ARENA_STR(0x2BC));
        ARENA_CHECK(pool, chunkFd(p) != 0 && chunkBk(chunkFd(p)) == p, F(0x50), ARENA_STR(0x144),
                    p, ARENA_STR(0x2F8));
        ARENA_CHECK(pool, chunkBk(p) != 0 && chunkFd(chunkBk(p)) == p, F(0x51), ARENA_STR(0x144),
                    p, ARENA_STR(0x320));
    } else {
        ARENA_CHECK(pool, size == 4, F(0x52), ARENA_STR(0xA4), p, ARENA_STR(0x348), size);
    }
}

/* A chunk that must be in use, with its free neighbours. */
extern "C" void fn_8001157C(igArenaPoolRange* pool, Chunk* p) {
    igU8* flags = lbl_80232898;
    char* strings = lbl_801EEB98;
    Chunk* prev;
    igArenaState* m = pool->_08;
    fn_80010B60(pool, p);
    if (chunkDirect(p))
        return;

    ARENA_CHECK(pool, chunkPrevInUse(p + chunkSize(p)), F(0x53), ARENA_STR(0x144), p,
                ARENA_STR(0x378));
    Chunk* next = p + chunkSize(p);
    if (!chunkPrevInUse(p)) {
        prev = p - chunkWord(p, -4);
        ARENA_CHECK(pool, prev + chunkSize(prev) == p, F(0x54), ARENA_STR(0x144), p,
                    ARENA_STR(0x3B4));
        fn_80010ECC(pool, prev);
    }
    if (next == ARENA_TOP(m)) {
        ARENA_CHECK(pool, chunkPrevInUse(next), F(0x55), ARENA_STR(0x144), p, ARENA_STR(0x3D0));
        ARENA_CHECK(pool, chunkSize(next) >= 16, F(0x56), ARENA_STR(0xA4), p, ARENA_STR(0x40C),
                    chunkSize(next));
    } else if (!chunkPrevInUse(next + chunkSize(next))) {
        fn_80010ECC(pool, next);
    }
}

/* A chunk about to be handed out for `request` bytes. */
extern "C" void fn_80011970(igArenaPoolRange* pool, Chunk* p, igU32 request) {
    igU8* flags = lbl_80232898;
    char* strings = lbl_801EEB98;
    igArenaState* m = pool->_08;
    igU32 size = chunkSize(p);
    igU32 high = pool->highAddress();
    igU32 low = pool->lowAddress();
    if (!chunkDirect(p)) {
        if (p != ARENA_TOP(m)) {
            if (ARENA_FLAGS(m) & 1) {
                ARENA_CHECK(pool, (igU32)p >= low, F(0x57), ARENA_STR(0xA4), p,
                            ARENA_STR(0x43C), low);
                ARENA_CHECK(pool, (igU32)(p + size) <= high, F(0x58), ARENA_STR(0xA4), p,
                            ARENA_STR(0x45C), ARENA_TOP(m));
            }
        } else {
            ARENA_CHECK(pool, size >= 16, F(0x59), ARENA_STR(0xA4), p, ARENA_STR(0x47C), 16);
            ARENA_CHECK(pool, chunkPrevInUse(p), F(0x5A), ARENA_STR(0x144), p, ARENA_STR(0x498));
        }
    } else {
        ARENA_CHECK(pool, !chunkDirect(p), F(0x5B), ARENA_STR(0x144), p, ARENA_STR(0x4B0));
    }
    ARENA_CHECK(pool, size >= 16, F(0x5C), ARENA_STR(0xA4), p, ARENA_STR(0x4C8), size);
    ARENA_CHECK(pool, !((igU32)(p + chunkHeaderSize(p)) & 7), F(0x5D), ARENA_STR(0x144), p,
                ARENA_STR(0x4FC));
    ARENA_CHECK(pool, (igS32)(size - request) >= 0, F(0x5E), ARENA_STR(0xA4), p,
                ARENA_STR(0x520), size);
    ARENA_CHECK(pool, (igS32)(size - (request + 16)) < 0, F(0x5F), ARENA_STR(0xA4), p,
                ARENA_STR(0x54C), size);
}

/* A chunk just handed out: the checks above plus its in-use bit. */
extern "C" void fn_80011EE0(igArenaPoolRange* pool, Chunk* p, igU32 request) {
    fn_80011970(pool, p, request);
    ARENA_CHECK(pool, chunkPrevInUse(p), lbl_802328F8, lbl_801EECDC, p, lbl_801EF110);
}
