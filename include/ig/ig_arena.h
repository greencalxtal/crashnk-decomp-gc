#ifndef IG_ARENA_H
#define IG_ARENA_H

/* ============================================================================
 * include/ig/ig_arena.h - Intrinsic Alchemy arena/malloc block headers.
 *
 * Evidence tags: [GC] verified on the GCNE7D retail image,
 *                [PS2] transferred from cnk-decomp, [U] unverified.
 *
 * The block header below is [GC]-verified: it is the layout used by
 * tools/seeds/igArena_getMemorySize.c, which reproduces the retail instruction
 * patterns of igArenaMemoryPool::getMemorySize (docs/TOOLCHAIN.md, round 3):
 *   - the 20-bit `size` field is read with `rlwinm r,r,24,12,31`;
 *   - `extra`/`eflag` are the u16 at +8, and byte size is reconstructed as
 *     `size + (extra << 20)` (the `<<20` folds into one `rlwinm`).
 *   - the block flag byte is the byte immediately before the payload, tested
 *     as a u8 bitfield `{f7:7, g1:1}` compared against 1; `if (blk->bit == 0)`
 *     is the spelling that reproduces the retail branch layout.
 *
 * Do not use this header to model the whole pool: only the block header and
 * the two pool fields read by getMemorySize are known. The pool's other
 * members (block list head, sentinels, arena state) are unresolved. [U]
 * ========================================================================== */

#include "ig/ig_types.h"

/* Debug-build allocation prefix magic [GC] (compared at ptr - 4). */
#define IG_ARENA_DEBUG_MAGIC 0x5556AAAFu

/* [GC] Alchemy arena block header.
 *
 * Allocations return a pointer past this header (plus the debug prefix when
 * present). The header immediately precedes the payload and is 12 bytes when
 * the flag byte at ptr[-1] is set, otherwise it is addressed at ptr - 4 (the
 * trailing fields are not part of the block in that case).
 *
 * Bitfield order follows the Metrowerks big-endian allocation order used by
 * the retail object: first declared field occupies the most significant bits.
 * Member names pad4/f24 are placeholders - their meaning is unknown. */
typedef struct igArenaBlock {
    igU32 pad4 : 4;   /* unknown, high nibble */
    igU32 size : 20;  /* low 20 bits of the byte size */
    igU32 f24  : 7;   /* unknown */
    igU32 bit  : 1;   /* 0 = size in `size`, 1 = size spans `extra` too */
    igU32 w4;         /* unknown word at +4 */
    igU16 extra : 12; /* high bits of the size (added as extra << 20) */
    igU16 eflag : 4;  /* unknown */
} igArenaBlock;

IG_STATIC_ASSERT(sizeof(igArenaBlock) == 12, igarenablock_is_12_bytes);
IG_STATIC_ASSERT(IG_OFFSETOF(igArenaBlock, w4) == 4, igarenablock_w4_at_4);

/* [GC] Flag byte stored at payload[-1]. `g1` is the LSB of the byte. */
typedef struct igArenaFlagByte {
    igU8 f7 : 7;
    igU8 g1 : 1;
} igArenaFlagByte;

IG_STATIC_ASSERT(sizeof(igArenaFlagByte) == 1, igarenaflagbyte_is_1_byte);

/* [GC] Partial view of igArenaMemoryPool: only the two fields touched by
 * igArenaMemoryPool::getMemorySize are known. This is NOT the class layout;
 * it exists so the verified offsets can be expressed in C without inventing
 * the rest of the object. */
typedef struct igArenaPoolView {
    igU8  pad00[0x6C];
    igS32 field_6C;  /* compared against 1 before the debug state check */
    igU32 field_70;  /* bit 0 gates the debug-prefix path */
} igArenaPoolView;

IG_STATIC_ASSERT(IG_OFFSETOF(igArenaPoolView, field_6C) == 0x6C, pool_0x6c);
IG_STATIC_ASSERT(IG_OFFSETOF(igArenaPoolView, field_70) == 0x70, pool_0x70);

/* Reconstructed byte size of a block [GC]: */
#define IG_ARENA_BLOCK_SIZE(blk) \
    ((blk)->bit == 0 ? (blk)->size : ((blk)->size + ((igU32)(blk)->extra << 20)))

/* igMallocMemoryPool is a sibling allocator named by GCNE7D pool asserts
 * ("igMallocMemoryPool[%d](E100) - refused request of %d bytes"), but no
 * member layout is recovered. Left undeclared on purpose. [GC]/[U] */

#endif /* IG_ARENA_H */
