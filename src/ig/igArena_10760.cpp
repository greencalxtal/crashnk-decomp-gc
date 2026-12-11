// Engine unit .text 0x80010760..0x80010B60: arena set-up (1 function). Empties
// the bins and, when the pool was given a fixed size, turns the whole raw block
// into the top chunk. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: retail writes the header through bitfields; here the same bits
// are written with masks.

#include "ig/ig_arena_chunk.h"
#include "ig/ig_vtable.h"

extern "C" igU8 lbl_802328D4;
extern "C" igU8 lbl_802328D5;
extern "C" void fn_8006F920();

class SystemAllocator {
public:
    IG_MWCC_VT_HEADER();
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11)
#undef V
    virtual igU32 vf_038();
};
extern "C" SystemAllocator* lbl_80233B78;

class RawPool : public igArenaMemoryPool {
public:
    virtual void v87();
};

extern "C" void fn_80010760(igArenaMemoryPool* pool) {
    igArenaState* m = pool->_08;
    fn_8006F920();
    for (int i = 0; i < ARENA_BIN_COUNT; i++) {
        Chunk* bin = ARENA_BIN(m, i);
        chunkFd(bin) = bin;
        chunkBk(bin) = bin;
    }
    ARENA_FIELD(m, igU32, 0x7C8) = 0;
    ARENA_FIELD(m, igU32, 0x7D4) = 0;
    ARENA_FIELD(m, igU32, 0x7CC) = 0x40000;
    ARENA_FIELD(m, igU32, 0x7C4) = 0x40000;
    ARENA_FLAGS(m) |= 1;
    m->_000 = (m->_000 & 3) | 0x48;

    if (pool->_50 == 0) {
        ARENA_TOP(m) = (Chunk*)m + 0x48;
    } else {
        /* vtable +0x5C: the raw memory given to the pool */
        typedef igU32 (*GetMemory)(igArenaMemoryPool*);
        igU32 memory = ((GetMemory)(*(void***)pool)[0x5C / 4])(pool);
        ARENA_CHECK(pool, memory != 0, lbl_802328D4, ARENA_STR(0x8));
        if ((memory & 7) != 4) {
            igU32 old = memory;
            memory = ((memory + 7) & ~7) + 4;
            pool->_50 -= (long long)(igS32)(memory - old);
        }
        ARENA_CHECK(pool, (igU64)16 < pool->_50, lbl_802328D5, ARENA_STR(0x44), 16);

        ARENA_TOP(m) = (Chunk*)memory;
        Chunk* top = ARENA_TOP(m);
        igU32 align = pool->_64;
        igU32 size = (igU32)pool->_50;
        igU32 payload;

        top[3] = (top[3] & ~0xF8) | ((align << 2) & 0xF8);
        top[3] &= ~0x02;
        top[3] &= ~0x04;
        top[0] &= ~0x80;
        align >>= 1;

        if (size != 0 && !(size >= 0x100004 || align >= 32)) {
            top[3] &= ~0x01;
            top[0] &= ~0x70;
            payload = size - 4;
        } else {
            if (size != 0) {
                payload = size - 12;
                chunkHalf(top, 8) = (chunkHalf(top, 8) & ~0xFFF0) | ((payload >> 16) & 0xFFF0);
                chunkWord(top, 8) =
                    (chunkWord(top, 8) & ~0x000FFF00) | (((align >> 5) << 8) & 0x000FFF00);
            } else {
                payload = 0xFFFFFFFF;
                chunkHalf(top, 8) |= 0xFFF0;
                chunkWord(top, 8) = (chunkWord(top, 8) & ~0x000FFF00) | ((align << 3) & 0x000FFF00);
            }
            top[3] |= 0x01;
            top[11] |= 0x01;
            top[11] &= ~0x80;
            top[11] &= ~0x40;
            top[11] &= ~0x3E;
            top[0] = (top[0] & ~0x70) | 0x20;
        }
        chunkWord(top, 0) = (chunkWord(top, 0) & ~0x0FFFFF00) | ((payload << 8) & 0x0FFFFF00);
        ARENA_TOP(m)[0] |= 0x80;
    }
    ARENA_FIELD(m, igU32, 0x7DC) = lbl_80233B78->vf_038();
}
