#ifndef IG_IGB_H
#define IG_IGB_H

/* ============================================================================
 * include/ig/ig_igb.h - "Intrinsic Geometry Binary" (IGB) container layout.
 *
 * Origin: PS2 decomp reference YacaloX-Studios/cnk-decomp
 *   tools/igb_lib.py           byte-verified parser (454/483 PS2 assets)
 *   docs/01_FORMATS.md         format notes (header list there is v5-flavoured
 *                              and disagrees with the parser; the parser wins)
 * Evidence tags: [GC] verified on GCNE7D, [PS2] PS2-side, [U] unverified.
 *
 * GCNE7D relevance: the DOL contains "igIGBFile::readFile(%s)",
 * "igIGBFile::readFile() - External Entry ...", the ig*MetaField type-name
 * pool and ".igb"/"%s.igm" strings, so the same loader family is present. [GC]
 * All 487 GCNE7D .igb files parse completely with this layout
 * (port/tools/gc_assets.py): version 5 and little-endian, as on the PS2. The
 * GameCube engine swaps them at load (fn_80040F7C). [GC]
 *
 * Stream order:
 *   header (5 x {size,count}, magic 0xFADA, version)
 *   type table           (sections[4]): count x igMetaFieldDef + names,
 *                        then igIGBPoolSection + memory pool names
 *   struct table         (sections[1]): count x igMetaObjectDef + names +
 *                        fieldCount x igMetaFieldEntry
 *   ref table            (sections[0]): count x igIGBRefHeader + payload
 *   top_object u32       (version 0x80000005 only)
 *   object table         (sections[2]): count x igIGBObjectHeader + blob
 *   static data          (sections[3]): one block per DATA ref, 4-aligned
 *   top_object u32       (version 0x80000004 only)
 * ========================================================================== */

#include "ig/ig_meta.h"

#define IG_IGB_MAGIC 0xFADAu            /* [PS2] endianness cookie */
#define IG_IGB_VERSION_4 0x80000004u    /* [PS2] top_object at end */
#define IG_IGB_VERSION_5 0x80000005u    /* [PS2] top_object after refs */
#define IG_IGB_INVALID_REF 0xFFFFFFFFu  /* [PS2] parser INVALID_REF */

/* One (size,count) pair of the 5-pair IGB header. [PS2]
 *
 * The five pairs are, in file order: refs, structs, objects, static data,
 * types. This is the order the byte-verified parser uses; docs/01_FORMATS.md
 * lists a different (v5) order and should not be trusted over the parser. */
typedef struct igIGBSection {
    igU32 size;
    igU32 count;
} igIGBSection;

IG_STATIC_ASSERT(sizeof(igIGBSection) == 8, igigbsection);

/* File header, 48 bytes. [PS2] */
typedef struct igIGBHeader {
    igIGBSection refs;       /* sections[0] */
    igIGBSection structs;    /* sections[1] */
    igIGBSection objects;    /* sections[2] */
    igIGBSection data;       /* sections[3] */
    igIGBSection types;      /* sections[4] */
    igU32 magic;             /* IG_IGB_MAGIC */
    igU32 version;           /* IG_IGB_VERSION_4 / _5, high bits = flags [U] */
} igIGBHeader;

IG_STATIC_ASSERT(sizeof(igIGBHeader) == 48, igigbheader_is_48_bytes);
IG_STATIC_ASSERT(IG_OFFSETOF(igIGBHeader, magic)   == 40, magic_at_0x28);
IG_STATIC_ASSERT(IG_OFFSETOF(igIGBHeader, version) == 44, version_at_0x2c);

/* Memory pool names, after the type table ("ImageData", "VertexData", ...;
 * the PS2 parser calls them shader symbols). Followed by `poolCount` u32 name
 * lengths and that many NUL-terminated names. [GC] */
typedef struct igIGBPoolSection {
    igU32 size;
    igU32 unk04;        /* meaning unknown [U] */
    igU32 poolCount;
} igIGBPoolSection;

IG_STATIC_ASSERT(sizeof(igIGBPoolSection) == 12, igigbpoolsection);

/* Reference kinds. [PS2] */
#define IG_IGB_REF_OBJECT 3u
#define IG_IGB_REF_DATA   4u

/* Common 12-byte reference header. [PS2]
 *   type    IG_IGB_REF_OBJECT or IG_IGB_REF_DATA
 *   size    total record size: 16 for object refs, 28 for data refs
 *   unk08   always 0 in valid CNK refs (parser sanity check) */
typedef struct igIGBRefHeader {
    igU32 type;
    igU32 size;
    igU32 unk08;
} igIGBRefHeader;

IG_STATIC_ASSERT(sizeof(igIGBRefHeader) == 12, igigbrefheader);

/* Object reference payload (+12..+16). [PS2] structId indexes the struct
 * (MetaObject) table. */
typedef struct igIGBObjectRef {
    igU32 structId;
} igIGBObjectRef;

/* Static-data reference payload (+12..+28). [PS2]
 *   dataSize  byte length of the block in the static-data section
 *   dataType  element type, index into the type table [GC]
 *   unk08     low byte 0 or 1, the rest may be 0xCD fill; meaning unknown [U]
 *   pool      index into the memory pool names, -1 for none [GC] */
typedef struct igIGBDataRef {
    igU32 dataSize;
    igU32 dataType;
    igU32 unk08;
    igS32 pool;
} igIGBDataRef;

_Static_assert(sizeof(igIGBObjectRef) == 4,  "object ref payload");
IG_STATIC_ASSERT(sizeof(igIGBDataRef)   == 16, data_ref_payload);

/* Object record header, followed by (size - 8) bytes of field data. [PS2]
 * The field data is laid out according to the MetaObject's igMetaFieldEntry
 * list; every field is padded to 4 bytes in the stream. */
typedef struct igIGBObjectHeader {
    igU32 structId;   /* 0xFFFFFFFF terminates a truncated object table */
    igU32 size;       /* total record size including this 8-byte header */
} igIGBObjectHeader;

IG_STATIC_ASSERT(sizeof(igIGBObjectHeader) == 8, igigbobjectheader);

/* Convenience sizes for the two legal reference records. [PS2] */
#define IG_IGB_REF_RECORD_OBJECT 16u
#define IG_IGB_REF_RECORD_DATA   28u

#endif /* IG_IGB_H */
