#ifndef IG_META_H
#define IG_META_H

/* ============================================================================
 * include/ig/ig_meta.h - MetaField / MetaObject definitions as they appear in
 * the serialized IGB type tables.
 *
 * Origin: PS2 decomp reference YacaloX-Studios/cnk-decomp
 *   docs/01_FORMATS.md  ("MetaField" / "MetaObject" sections)
 *   tools/igb_lib.py    (_read_types / _read_structs, byte-verified parser)
 * Evidence tags: [GC] verified on GCNE7D, [PS2] PS2-side, [U] unverified.
 *
 * Only the *file* (serialized) records are defined here. The runtime class
 * layouts igMetaObject / igMetaField are NOT recoverable from the shipped
 * image and are deliberately left opaque - do not guess them.
 *
 * The ig*MetaField type-name pool is shared: all 45 names found in the PS2
 * binary (SLUS_206.49) also occur in GCNE7D main.dol/main.rel; GCNE7D has 5
 * more (igMemoryDescriptorMetaField, igShortArrayMetaField,
 * igVec3fArrayMetaField, igVertexBlendShaderCapsInfoMetaField,
 * igVirtualCFuncMetaField). [GC][PS2]
 *
 * Shared names (evidence: exact ASCII strings in both binaries):
 *   igMetaField, igRefMetaField, igBoolMetaField, igCharArrayMetaField,
 *   igCharMetaField, igCharMetricsMetaField, igCompoundMetaField,
 *   igDependencyMetaField, igDoubleArrayMetaField, igDoubleMetaField,
 *   igEnumArrayMetaField, igEnumMetaField, igFloatArrayMetaField,
 *   igFloatMetaField, igIntArrayMetaField, igIntMetaField,
 *   igLongArrayMetaField, igLongMetaField, igMatrix44fArrayMetaField,
 *   igMatrix44fMetaField, igMemoryRefArrayMetaField, igMemoryRefMetaField,
 *   igObjectRefArrayMetaField, igObjectRefMetaField, igRawRefArrayMetaField,
 *   igRawRefMetaField, igShortMetaField, igStringArrayMetaField,
 *   igStringMetaField, igStructMetaField, igTrackedElementMetaField,
 *   igUnsignedCharArrayMetaField, igUnsignedCharMetaField,
 *   igUnsignedIntArrayMetaField, igUnsignedIntMetaField,
 *   igUnsignedLongArrayMetaField, igUnsignedLongMetaField,
 *   igUnsignedShortArrayMetaField, igUnsignedShortMetaField,
 *   igVec2fMetaField, igVec3fMetaField, igVec4fArrayMetaField,
 *   igVec4fMetaField, igVec4ucMetaField, igBoolArrayMetaField
 * ========================================================================== */

#include "ig/ig_types.h"

/* ---------------------------------------------------------------------------
 * Serialized MetaField header [PS2], immediately followed by `nameLength`
 * bytes of NUL-terminated ASCII type name (padded to 4 in the stream).
 *
 * The parser treats the two u32 after the length as opaque (u_bool/u_val).
 * Their meaning is not proven; candidate readings are "is array" and a base
 * type id. Keep them opaque until a GC-side consumer proves otherwise. [U]
 * ------------------------------------------------------------------------ */
typedef struct igMetaFieldDef {
    igU32 nameLength;  /* includes the NUL terminator */
    igU32 unk04;       /* parser: u_bool */
    igU32 unk08;       /* parser: u_val  */
} igMetaFieldDef;

IG_STATIC_ASSERT(sizeof(igMetaFieldDef) == 12, igmetafielddef_is_a_12_byte_record);

/* ---------------------------------------------------------------------------
 * Serialized MetaObject (a.k.a. struct definition) header [PS2].
 *
 * Followed by: `nameLength` bytes of NUL-terminated name, then `fieldCount`
 * 6-byte igMetaFieldEntry records.
 *
 *   parent < 0   -> no parent
 *   isMaster     -> parser's "is_master" flag; semantics unproven [U]
 * ------------------------------------------------------------------------ */
typedef struct igMetaObjectDef {
    igU32 nameLength;   /* includes the NUL terminator */
    igU32 isMaster;     /* parser: is_master */
    igU32 unk08;        /* parser: u_val1 */
    igU32 fieldCount;
    igS32 parent;       /* -1 = none */
    igU32 unk14;        /* parser: u_val2 */
} igMetaObjectDef;

IG_STATIC_ASSERT(sizeof(igMetaObjectDef) == 24, igmetaobjectdef_is_a_24_byte_record);
IG_STATIC_ASSERT(IG_OFFSETOF(igMetaObjectDef, parent)     == 16, parent);
IG_STATIC_ASSERT(IG_OFFSETOF(igMetaObjectDef, fieldCount) == 12, fieldcount);

/* ---------------------------------------------------------------------------
 * One entry of a MetaObject's field list [PS2].
 *
 *   metaFieldIndex  index into the file's MetaField table
 *   slot            field slot number the object stores this field in
 *   size            serialized byte size of the field in the object blob
 * ------------------------------------------------------------------------ */
typedef struct igMetaFieldEntry {
    igU16 metaFieldIndex;
    igU16 slot;
    igU16 size;
} igMetaFieldEntry;

IG_STATIC_ASSERT(sizeof(igMetaFieldEntry) == 6, igmetafieldentry_is_a_6_byte_record);

/* Runtime classes: names exist in GCNE7D ("igMetaObject:  ", and
 * fn_80057240 builds one lazily next to an igObjectRefMetaField table), but
 * their member layout is unknown. Forward declarations only. [GC]/[U] */
typedef struct igMetaObject igMetaObject;
typedef struct igMetaField  igMetaField;

#endif /* IG_META_H */
