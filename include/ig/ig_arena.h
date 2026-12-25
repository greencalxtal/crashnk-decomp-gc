#ifndef IG_ARENA_H
#define IG_ARENA_H

/* ============================================================================
 * include/ig/ig_arena.h - Intrinsic Alchemy arena memory pool.
 *
 * Evidence tags: [GC] verified on the GCNE7D retail image,
 *                [U] unverified.
 *
 * [GC] items are those src/ig/igArenaMemoryPool.cpp matches byte for byte.
 * The rest of the pool (block list, sentinels, arena state) is unresolved.
 * ========================================================================== */

#include "ig/ig_types.h"

/* [GC] Word before the payload of a debug-prefixed allocation (the "head
 * sentinel"). The word before it holds the prefix size. */
#define IG_ARENA_HEAD_SENTINEL 0xAAAAAAAFu

/* [GC] Alchemy arena block header.
 *
 * It starts at payload - 4, or at payload - 12 when `bit` of the header at
 * payload - 4 is set. Only the long form has `w4`, `extra` and `eflag`.
 *
 * Metrowerks allocates bitfields from the most significant bit. The names
 * come from how fn_8001B060 / fn_8001B618 use the fields. */
typedef struct igArenaBlock {
    igU32 pad4 : 4;      /* low 3 bits: header words before the tail - 1 */
    igU32 size : 20;     /* low 20 bits of the byte size */
    igU32 poolLo : 5;    /* memory pool index, low 5 bits */
    igU32 small : 1;     /* 1 = item of a small-block page */
    igU32 smallLong : 1; /* small item: page offset is 6 bytes back, not 4 */
    igU32 bit : 1;       /* 1 = long header, size spans `extra` too */
    igU32 w4;            /* unknown word at +4 */
    igU32 extra : 12;    /* high bits of the size (added as extra << 20) */
    igU32 poolHi : 12;   /* memory pool index, bits above poolLo */
    igU32 unkB : 1;
    igU32 external : 1;  /* 1 = freed through the system allocator */
    igU32 unkB2 : 6;
} igArenaBlock;

IG_STATIC_ASSERT(sizeof(igArenaBlock) == 12, igarenablock_is_12_bytes);
IG_STATIC_ASSERT(IG_OFFSETOF(igArenaBlock, w4) == 4, igarenablock_w4_at_4);

#ifdef __cplusplus
#include "ig/ig_object.h"

/* [GC] Memory pool lock object held by the pool at +0x10 (class unknown):
 * the pool calls vtable +0x78 before a critical section and +0x70 after it.
 * vf_050, vf_054, vf_070 and vf_078 all return igResult by hidden pointer
 * (retail passes it in r3, verified in fn_80019768 / fn_80019BE4). */
class igPoolLock : public igObject {
public:
    virtual igResult vf_050();
    virtual igResult vf_054();
    virtual void vf_058();
    virtual void vf_05C();
    virtual void vf_060();
    virtual void vf_064();
    virtual void vf_068();
    virtual void vf_06C();
    virtual igResult vf_070();          /* leave */
    virtual void vf_074();
    virtual igResult vf_078(igU8 wait); /* enter */
};

/* [GC] Arena pool state, 0x814 bytes at igArenaMemoryPool::_08 (a dlmalloc
 * `malloc_state`: 95 bins of 20 bytes from +0x34 and the fields read by
 * checkHeap/trim). Only the members used so far are named. */
struct igArenaState {
    igU32 _000;        /* bit 1 = "has fast chunks" flag family */
    igU32 _004[0x1F8]; /* fast bins and regular bins */
    igU32 _7E4;
    igS32 _7E8;
    igS32 _7EC;
    igU32 _7F0;
    igU32 _7F4;
    igU32 _7F8;
    igU32 _7FC;
    igU32 _800;
    igU32 _804;
    igU32 _808;
    igU32 _80C; /* lowest address seen */
    igU32 _810; /* highest address seen */
};

IG_STATIC_ASSERT(sizeof(igArenaState) == 0x814, igarenastate_is_0x814_bytes);

/* [GC] Alchemy memory pool backed by a dlmalloc-style arena allocator (retail
 * sizeof == 0x90). The vtable has 94 slots (retail `__vt__igArenaMemoryPool`,
 * not defined here); the ones this tree calls are declared below.
 *
 *   vf_0B4(size)               allocate
 *   vf_0E4(ptr)                free  (= vf_160(ptr, -1, alignment))
 *   vf_160(ptr, size, align)   the allocator core (fn_8001B618)
 *
 * Slots up to vf_050 are igObject's. */
class igArenaMemoryPool : public igObject {
public:
    igU32 getMemorySize(void* ptr) const;

    virtual igU8 vf_050(igU32 size, igS32 flag); /* out of memory: nonzero means retry */
    virtual void vf_054();
    virtual void vf_058();
    virtual void* vf_05C(); /* the raw memory given to the pool */
    virtual void vf_060();
    virtual void vf_064();
    virtual igU8 vf_068();
    virtual void vf_06C();
    virtual void vf_070();
    virtual void vf_074();
    virtual igU8 vf_078();
    virtual igResult vf_07C(igU8 flag);
    virtual void vf_080();
    virtual void vf_084();
    virtual void vf_088();
    virtual void vf_08C();
    virtual void vf_090();
    virtual void vf_094();
    virtual void vf_098();
    virtual void vf_09C();
    virtual void vf_0A0();
    virtual void vf_0A4();
    virtual void vf_0A8();
    virtual void vf_0AC();
    virtual void vf_0B0();
    virtual void* vf_0B4(igU32 size); /* allocate */
    virtual void vf_0B8();
    virtual void vf_0BC();
    virtual void vf_0C0();
    virtual void vf_0C4();
    virtual void vf_0C8();
    virtual void vf_0CC();
    virtual void vf_0D0();
    virtual void vf_0D4();
    virtual igResult vf_0D8(igU16 count, igU32* sizes, void** out, igU16* aligns);
    virtual void vf_0DC();
    virtual void vf_0E0();
    virtual void vf_0E4(void* ptr); /* free */
    virtual void vf_0E8();
    virtual void vf_0EC();
    virtual void vf_0F0();
    virtual void vf_0F4();
    virtual void vf_0F8();
    virtual void vf_0FC();
    virtual void vf_100();
    virtual void vf_104();
    virtual void vf_108();
    virtual void vf_10C();
    virtual void vf_110();
    virtual void vf_114();
    virtual void vf_118();
    virtual void vf_11C();
    virtual void vf_120();
    virtual void vf_124();
    virtual void vf_128();
    virtual void vf_12C();
    virtual void vf_130();
    virtual void vf_134();
    virtual void vf_138();
    virtual void vf_13C();
    virtual void vf_140();
    virtual void vf_144();
    virtual void vf_148();
    virtual void vf_14C();
    virtual void vf_150();
    virtual void vf_154();
    virtual void vf_158();
    virtual igResult vf_15C();
    virtual void* vf_160(void* ptr, igU32 size, igU32 align); /* realloc */

    igArenaState* _08;
    igU8 _0C;                /* 1 = pool usable */
    igPoolLock* _10;         /* may be null */
    igS32 _14;
    igU8 _18;
    igU32 _1C;
    igU64 _20;               /* byte counters (64 bit) */
    igU64 _28;
    igU64 _30;
    igS32 _38;
    igS32 _3C;
    igS32 _40;
    igU32 _44;
    igU64 _48;
    igU64 _50;               /* size limit, 0 = none */
    igU32 _58;
    igU16 _5C;               /* default alignment */
    igU16 _5E;
    igObject* _60;
    igU32 _64;
    igS32 _68;               /* debug level */
    igS32 _6C;               /* >= 1 enables the head sentinel check */
    igU32 _70;               /* bit 0 = debug prefix, bit 3 = lock */
    igS32 _74;
    igU64 _78;
    igU64 _80;
    igU32 _88;
    igU32 _8C;
};

/* The retail size is an ILP32 fact: host-dev (64-bit) has wider pointers. */
#if !defined(PORT) || PORT_ILP32
IG_STATIC_ASSERT(sizeof(igArenaMemoryPool) == 0x90, igarenamemorypool_is_0x90_bytes);
#endif
#endif

/* igMallocMemoryPool is a sibling allocator named by GCNE7D pool asserts
 * ("igMallocMemoryPool[%d](E100) - refused request of %d bytes"), but no
 * member layout is recovered. Left undeclared on purpose. [GC]/[U] */

#endif /* IG_ARENA_H */
