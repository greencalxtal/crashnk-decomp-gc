// Engine unit .text 0x80017570..0x80018974: arena realloc (1 function).
// Shrinks in place, grows into the top chunk or into a free neighbour, and
// otherwise allocates, copies and frees. Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: same paths; headers are written with masks.

#include "ig/ig_arena_chunk.h"

#pragma always_inline on

extern "C" void fn_8001157C(igArenaMemoryPool* pool, Chunk* p);
extern "C" void fn_80011FA0(igArenaMemoryPool* pool);
extern "C" void* fn_80014F24(igArenaMemoryPool* pool, igU32 request);
extern "C" void fn_80016540(igArenaMemoryPool* pool, void* memory);
extern "C" igU32 fn_8004E494(igArenaMemoryPool* pool);
extern "C" void* memcpy(void* dst, const void* src, unsigned long size);
extern "C" void* memmove(void* dst, const void* src, unsigned long size);
extern "C" const char lbl_801EFC08[]; /* "ncopies >= 3" */
extern "C" const char lbl_801EFC18[]; /* "newsize >= nb" */
extern "C" igU8 lbl_8023291E;
extern "C" igU8 lbl_8023291F;

class SystemAllocator {
public:
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
    V(12) V(13) V(14) V(15)
#undef V
    virtual void vf_048(void* out);
};
extern "C" SystemAllocator* lbl_80233B78;

inline Chunk* chunkOfMemory(void* memory) {
    Chunk* c = (Chunk*)memory - 4;
    if ((c[3] & 1) == 1)
        c = (Chunk*)memory - 12;
    return c;
}

/* vtable +0x50: the out of memory handler; nonzero means retry. */
inline igU8 outOfMemory(igArenaMemoryPool* pool, igU32 request, int kind) {
    typedef igU8 (*Handler)(igArenaMemoryPool*, igU32, int);
    return ((Handler)(*(void***)pool)[0x50 / 4])(pool, request, kind);
}

inline void checkChunk(igArenaMemoryPool* pool, Chunk* c) {
    if (pool->_68 >= 1)
        fn_8001157C(pool, c);
}

inline void setPrevInUse(Chunk* c, int value) { c[0] = (c[0] & ~0x80) | ((value << 7) & 0x80); }

extern "C" void* fn_80017570(igArenaMemoryPool* pool, void* memory, igU32 request) {
    if (pool->_68 >= 3) {
        pool->vf_15C();
        pool->vf_15C();
    }
    igArenaState* m = pool->_08;
    igU32 need = 0;
    if (*(igU8*)lbl_802329D0 != 0)
        pool->_64 = fn_8004E494(pool);
    if (memory == 0)
        return fn_80014F24(pool, request);

    if (request >= (igU32)-32) {
        if (!outOfMemory(pool, request, 1))
            return 0;
    } else {
        int header = (request >= 0x100000 || (pool->_64 >> 1) >= 32) ? 12 : 4;
        need = (request + header + 7) & ~7;
        if (need < 16)
            need = 16;
    }

    for (;;) {
        Chunk* c = chunkOfMemory(memory);
        igU32 size = chunkSize(c);
        int prevInUse = chunkPrevInUse(c);
        igU32 oldHeader = chunkHeaderSize(c);
        igU32 newHeader = (request >= 0x100000 || (pool->_64 >> 1) >= 32) ? 12 : 4;
        checkChunk(pool, c);

        if (!chunkDirect(c)) {
            igU32 newSize;
            Chunk* next;
            Chunk* top;

            if (size >= need) {
                if (size - need < 16) {
                    if (newHeader != oldHeader)
                        memmove(c + newHeader, c + oldHeader, request);
                    arenaSetHeader(c, pool->_64, request, size, 0, 0, 0, 0);
                    setPrevInUse(c, prevInUse);
                    return c + chunkHeaderSize(c);
                }
                newSize = size;
                goto split;
            }

            next = c + size;
            top = ARENA_TOP(m);
            if (next == top) {
                igU32 total = chunkSize(next) + size;
                if (total >= need + 16) {
                    if (newHeader != oldHeader)
                        memmove(c + newHeader, c + oldHeader, chunkPayload(c));
                    arenaSetHeader(c, pool->_64, request, need, 0, 0, 0, 0);
                    setPrevInUse(c, prevInUse);
                    ARENA_TOP(m) = c + need;
                    arenaSetHeader(ARENA_TOP(m), pool->_64, 0xFFFFFFFF, total - need, 0, 0, 0, 0);
                    ARENA_TOP(m)[0] |= 0x80;
                    return c + chunkHeaderSize(c);
                }
            }
            if (next != top && !chunkPrevInUse(next + chunkSize(next))) {
                newSize = chunkSize(next) + size;
                if (newSize >= need) {
                    arenaUnlink(next);
                    goto split;
                }
            }

            {
                void* moved = fn_80014F24(pool, request);
                if (!moved)
                    return 0;
                Chunk* n = chunkOfMemory(moved);
                prevInUse = chunkPrevInUse(c);
                igU32 movedSize = chunkSize(n);
                if (n == next) {
                    /* the new block follows this one: join them */
                    if (pool->_68 >= 3)
                        fn_80011FA0(pool);
                    newSize = movedSize + size;
                    goto split;
                }
                igU32 bytes = size - 4;
                igU32 words = bytes >> 2;
                ARENA_CHECK(pool, words >= 3, lbl_8023291E, lbl_801EFC08);
                if (words > 9) {
                    memcpy(moved, memory, bytes);
                } else {
                    igU32* to = (igU32*)moved;
                    igU32* from = (igU32*)memory;
                    to[0] = from[0];
                    to[1] = from[1];
                    to[2] = from[2];
                    if (words > 4) {
                        to[3] = from[3];
                        to[4] = from[4];
                        if (words > 6) {
                            to[5] = from[5];
                            to[6] = from[6];
                            if (words > 8) {
                                to[7] = from[7];
                                to[8] = from[8];
                            }
                        }
                    }
                }
                fn_80016540(pool, memory);
                checkChunk(pool, n);
                return n + chunkHeaderSize(n);
            }

        split: {
            ARENA_CHECK(pool, newSize >= need, lbl_8023291F, lbl_801EFC18);
            igU32 rest = newSize - need;
            if (rest == 0) {
                if (newHeader != oldHeader)
                    memmove(c + newHeader, c + oldHeader, request);
                chunkWord(c, 0) =
                    (chunkWord(c, 0) & ~0x0FFFFF00) | ((request << 8) & 0x0FFFFF00);
                if (request >= 0x100000) {
                    chunkHalf(c, 8) =
                        (chunkHalf(c, 8) & ~0xFFF0) | ((request >> 16) & 0xFFF0);
                    if (!(c[3] & 1)) {
                        c[3] |= 0x01;
                        c[11] |= 0x01;
                        c[11] &= ~0x80;
                        c[11] &= ~0x40;
                        c[11] &= ~0x3E;
                        chunkWord(c, 8) &= ~0x000FFF00;
                    }
                }
                c[0] = (c[0] & ~0x70) |
                       (((((need - ((request + 3) & ~3)) >> 2) - 1) << 4) & 0x70);
                c[chunkSize(c)] |= 0x80;
                c[need] |= 0x80;
            } else if (rest < 16) {
                if (newHeader != oldHeader)
                    memmove(c + newHeader, c + oldHeader, request);
                arenaSetHeader(c, pool->_64, request, newSize, 0, 0, 0, 0);
                setPrevInUse(c, prevInUse);
                c[chunkSize(c)] |= 0x80;
            } else {
                if (newHeader != oldHeader)
                    memmove(c + newHeader, c + oldHeader, request);
                arenaSetHeader(c, pool->_64, request, need, 0, 0, 0, 0);
                setPrevInUse(c, prevInUse);
                Chunk* remainder = c + need;
                arenaSetHeader(remainder, pool->_64, 0xFFFFFFFF, rest, 0, 0, 0, 0);
                remainder[0] |= 0x80;
                remainder[rest] |= 0x80;
                fn_80016540(pool, remainder + chunkHeaderSize(remainder));
            }
            checkChunk(pool, c);
            return c + chunkHeaderSize(c);
        }
        }

        /* A chunk obtained directly from the system cannot be resized. */
        if (pool->_68 >= 2)
            fn_80011FA0(pool);
        if (!outOfMemory(pool, request, 3)) {
            if (pool->_70 & 0x80) {
                char buffer[16];
                lbl_80233B78->vf_048(buffer);
            }
            return 0;
        }
    }
}
