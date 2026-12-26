#ifndef IG_GFC_H
#define IG_GFC_H

/* ============================================================================
 * include/ig/ig_gfc.h - assets.gfc / assets.gob container layout.
 *
 * [GC] Everything here is checked on the whole GCNE7D archive (2091 files,
 * 3684 blocks) by port/tools/gc_assets.py. The gfc is big-endian:
 *
 *   igGfcHeader
 *   igGfcBlock  [blockCount]
 *   igU32       [blockCount]   adler32 of each whole frame
 *   igGfcFile   [fileCount]
 *   igGfcName   [fileCount]
 *
 * The PS2 notes this file first came from (YacaloX-Studios/cnk-decomp,
 * docs/05_GFC_SPEC.md) describe the same tables as "type A/B records".
 * ========================================================================== */

#include "ig/ig_types.h"

#define IG_GFC_MAGIC        0x00008008u
#define IG_GFC_END_OF_CHAIN 0x00007FFFu /* igGfcBlock.next of a last block */
#define IG_GFC_CHUNK_SIZE   0x10000u    /* contents of every block but the last */
#define IG_GOB_ALIGNMENT    0x800u      /* every frame starts on this boundary */

typedef struct igGfcHeader {
    igU32 magic;      /* IG_GFC_MAGIC */
    igU32 gobSize;    /* size of assets.gob in bytes */
    igU32 blockCount;
    igU32 fileCount;
} igGfcHeader;

IG_STATIC_ASSERT(sizeof(igGfcHeader) == 16, iggfcheader_is_16_bytes);

typedef struct igGfcBlock {
    igU32 frameSize;  /* 5-byte header + payload + trailer, without padding */
    igU32 gobOffset;
    igU32 next;       /* index of the next block of the file */
} igGfcBlock;

IG_STATIC_ASSERT(sizeof(igGfcBlock) == 12, iggfcblock_is_12_bytes);

typedef struct igGfcFile {
    igU32 pathCrc;    /* crc32 of the path, ".\\dir\\name" */
    igU32 size;       /* decompressed */
    igU32 firstBlock;
} igGfcFile;

IG_STATIC_ASSERT(sizeof(igGfcFile) == 12, iggfcfile_is_12_bytes);

typedef struct igGfcName {
    char  path[64];   /* NUL-terminated; stale bytes follow */
    igU32 dataCrc;    /* crc32 of the decompressed contents */
    igU32 time;       /* Unix time */
} igGfcName;

IG_STATIC_ASSERT(sizeof(igGfcName) == 72, iggfcname_is_72_bytes);

/* assets.gob: frame header, 5 bytes, then the payload and "ENBL". */
#define IG_STBL_FORMAT_ZLIB  0x7Au
#define IG_STBL_FORMAT_RAW   0x30u
#define IG_STBL_TRAILER_SIZE 4u

typedef struct igStblFrameHeader {
    char magic[4];    /* "STBL" */
    igU8 format;      /* IG_STBL_FORMAT_ZLIB or IG_STBL_FORMAT_RAW */
} igStblFrameHeader;

IG_STATIC_ASSERT(sizeof(igStblFrameHeader) == 5, igstblframeheader_is_5_bytes);

#endif /* IG_GFC_H */
