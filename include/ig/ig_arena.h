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
 * Metrowerks allocates bitfields from the most significant bit. Member names
 * pad4/f24/w4/eflag are placeholders: their meaning is unknown. */
typedef struct igArenaBlock {
    igU32 pad4 : 4;   /* unknown, high nibble */
    igU32 size : 20;  /* low 20 bits of the byte size */
    igU32 f24  : 7;   /* unknown */
    igU32 bit  : 1;   /* 1 = long header, size spans `extra` too */
    igU32 w4;         /* unknown word at +4 */
    igU16 extra : 12; /* high bits of the size (added as extra << 20) */
    igU16 eflag : 4;  /* unknown */
} igArenaBlock;

IG_STATIC_ASSERT(sizeof(igArenaBlock) == 12, igarenablock_is_12_bytes);
IG_STATIC_ASSERT(IG_OFFSETOF(igArenaBlock, w4) == 4, igarenablock_w4_at_4);

#ifdef __cplusplus
/* [GC] Partial layout: only the members read by getMemorySize. */
class igArenaMemoryPool {
public:
    igU32 getMemorySize(void* ptr) const;

    igU8  _00[0x6C];
    igS32 _6C; /* >= 1 enables the head sentinel check */
    igU32 _70; /* bit 0 enables the debug-prefix path */
};
#endif

/* igMallocMemoryPool is a sibling allocator named by GCNE7D pool asserts
 * ("igMallocMemoryPool[%d](E100) - refused request of %d bytes"), but no
 * member layout is recovered. Left undeclared on purpose. [GC]/[U] */

#endif /* IG_ARENA_H */
