#ifndef IG_GFC_H
#define IG_GFC_H

/* ============================================================================
 * include/ig/ig_gfc.h - ASSETS.GFC / ASSETS.GOB container layout.
 *
 * Origin: PS2 decomp reference YacaloX-Studios/cnk-decomp
 *   docs/05_GFC_SPEC.md   verified against the PS2 ASSETS.GFC (222968 B) and
 *                         ASSETS.GOB (88710144 B)
 *   docs/01_FORMATS.md    earlier, partly superseded notes
 * Evidence tags: [GC] verified on GCNE7D, [PS2] PS2-side, [U] unverified.
 *
 * GCNE7D relevance: the image file table (orig/GCNE7D/files.txt) lists
 * `assets.gfc` and `assets.gob`, and the DOL contains "%s.gfc", "%s.gob",
 * "%s.igm" and the "eventTrackerFileName = Velocity.igm" /
 * "resourceTempMemoryPool.igm" strings. [GC]
 * Both the PS2 format and the GameCube are big-endian, but the GCNE7D
 * container contents were not parsed for this transfer: field semantics are
 * [PS2], the layout on GCNE7D is [U] until verified.
 * ========================================================================== */

#include "ig/ig_types.h"

#define IG_GFC_MAGIC      0x00008008u  /* [PS2] "GFC" endianness cookie */
#define IG_GFC_RECORD_TAG 0x00007FFFu  /* [PS2] field0 of a type-A record */

#define IG_STBL_FORMAT_ZLIB 0x7Au      /* [PS2] zlib payload */
#define IG_STBL_FORMAT_RAW  0x30u      /* [PS2] uncompressed payload */

/* --- ASSETS.GFC: master header, 24 bytes, big-endian u32 [PS2] ----------- */
typedef struct igGfcHeader {
    igU32 magic;             /* IG_GFC_MAGIC */
    igU32 gobSize;           /* size of ASSETS.GOB in bytes */
    igU32 stblCount;         /* number of STBL frames in the GOB */
    igU32 namedRecordCount;  /* number of type-A (named) records */
    igU32 unk10;             /* PS2: 0x113; meaning unknown [U] */
    igU32 firstDataOffset;   /* GOB offset of the first data block */
} igGfcHeader;

IG_STATIC_ASSERT(sizeof(igGfcHeader) == 24, iggfcheader_is_24_bytes);

/* --- ASSETS.GFC: master record table, 12 bytes per record [PS2] --------
 * The table starts at +24 and runs to EOF, 12 bytes per record. Two record
 * kinds are interleaved in GOB order:
 *
 *   type A: field0 == 0x7FFF, field1 = stored frame size (5-byte STBL header
 *           + payload + 4-byte "ENBL" trailer), field2 = GOB offset.
 *   type B: field0 = sequential id, field1 = size, field2 = GOB offset.
 *           The type-B size field does NOT match the STBL framing on PS2 and
 *           its layout is unresolved; do not trust field1 for type B. [U]
 *
 * The name pool (section 4 of docs/05_GFC_SPEC.md) is a separate,
 * variable-length structure; it is intentionally not typed here because its
 * CRC/extra fields are only partly explained. */
typedef struct igGfcRecord {
    igU32 field0;
    igU32 field1;
    igU32 field2;
} igGfcRecord;

IG_STATIC_ASSERT(sizeof(igGfcRecord) == 12, iggfcrecord_is_12_bytes);

/* --- ASSETS.GOB: STBL frame header, 5 bytes [PS2] -----------------------
 * Payload length is implicit: it runs to the next "STBL" magic. A zlib
 * payload decompresses to the asset; a raw payload is already the asset.
 * Frame size in the GFC record covers 5 + payload + 4-byte "ENBL" trailer. */
typedef struct igStblFrameHeader {
    char   magic[4];  /* "STBL" */
    igU8   format;    /* IG_STBL_FORMAT_ZLIB or IG_STBL_FORMAT_RAW */
} igStblFrameHeader;

IG_STATIC_ASSERT(sizeof(igStblFrameHeader) == 5, igstblframeheader_is_5_bytes);

#define IG_STBL_TRAILER_SIZE 4u  /* [PS2] "ENBL" trailer, not part of payload */

#endif /* IG_GFC_H */
