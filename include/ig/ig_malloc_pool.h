#ifndef IG_MALLOC_POOL_H
#define IG_MALLOC_POOL_H

/* Members of the malloc-backed memory pool (retail asserts call it
 * igMallocMemoryPool), units 0x8004878C..0x80049B3C. Names are descriptive. */

#include "ig/ig_object.h"

struct igMallocPool {
    void* vtable;       /* +0x00 */
    igU32 refCount;     /* +0x04 */
    igU8 usable;        /* +0x08 */
    igObject* lock;     /* +0x0C */
    igU64 used;         /* +0x10: requested bytes */
    igU64 total;        /* +0x18: bytes taken from the system */
    igU32 _20;
    igS32 allocCount;   /* +0x24 */
    igS32 freeCount;    /* +0x28 */
    igU8 _2C[4];
    igU64 limit;        /* +0x30 */
    igU64 _38;
    igU16 alignment;    /* +0x40 */
    igU8 _42[2];
    igObject* tracker;  /* +0x44: event tracker */
    igS32 debugLevel;   /* +0x48 */
    igU8 _4C[4];
    igU64 peakUsed;     /* +0x50 */
    igU64 peakTotal;    /* +0x58 */
    igS32 peakLive;     /* +0x60 */
};

#endif /* IG_MALLOC_POOL_H */
