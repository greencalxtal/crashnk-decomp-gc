#ifndef IG_TYPES_H
#define IG_TYPES_H

/* ============================================================================
 * include/ig/ig_types.h - Intrinsic Alchemy base types used by serialized
 * data (IGB meta fields).
 *
 * Origin: PS2 decomp reference YacaloX-Studios/cnk-decomp, docs/01_FORMATS.md
 *         plus tools/igb_lib.py (byte-verified parser for the same engine).
 * Evidence tags:
 *   [GC]  verified on the GCNE7D retail image (DOL/REL) or repo docs
 *   [PS2] transferred from cnk-decomp, verified on the PS2 build
 *   [U]   unverified for GCNE7D - treat as a working hypothesis
 *
 * The *names* igVec2f/igVec3f/igVec4f/igVec4uc/igMatrix44f are literal
 * strings in both binaries (igVec3fMetaField, igMatrix44fMetaField,
 * igVec4ucMetaField, ...), and the element counts are fixed by the IGB
 * serializer (2/3/4 floats, 16 floats). Member names below are conventional:
 * the engine's own field names are not recoverable from the shipped data.
 *
 * Nothing here is game data; layouts are reconstructed from format rules.
 * ========================================================================== */

/* Offset helper. __builtin_offsetof keeps the result an integer constant
 * expression, so it can be used in _Static_assert; the fallback is a plain
 * pointer difference for compilers without the builtin. */
#if defined(__GNUC__) || defined(__clang__)
#define IG_OFFSETOF(type, member) ((igU32)__builtin_offsetof(type, member))
#else
#define IG_OFFSETOF(type, member) \
    ((igU32)((char *)&((type *)0)->member - (char *)0))
#endif

/* Layout checks are a host/toolchain aid. They are compiled where a static
 * assertion is available (C11, GCC/Clang) and skipped on CodeWarrior GC,
 * where the layouts are instead validated by matching the retail code.
 * `tag` is a unique identifier per header, never a string. */
#if (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)) || \
    defined(__GNUC__) || defined(__clang__)
#define IG_STATIC_ASSERT(cond, tag) _Static_assert(cond, #tag)
#else
#define IG_STATIC_ASSERT(cond, tag) /* not checkable on this compiler */
#endif

/* Scalar typedefs are local to include/ig so a header this file is included
 * from cannot clash with dolphin/types.h (whose s32 is `signed long`, 8 bytes
 * on a 64-bit host). Sizes here are the ones the IGB format implies. */
typedef unsigned char      igU8;   /* [PS2] */
typedef signed char        igS8;   /* [PS2] */
typedef unsigned short     igU16;  /* [PS2] */
typedef signed short       igS16;  /* [PS2] */
typedef unsigned int       igU32;  /* [PS2] */
typedef signed int         igS32;  /* [PS2] */
typedef unsigned long long igU64;  /* [PS2] */
typedef signed long long   igS64;  /* [PS2] */
typedef float              igF32;  /* [PS2] */
typedef double             igF64;  /* [PS2] */

/* --- Math types referenced by the meta-field type pool ------------------- */

/* [PS2] name igVec2fMetaField; 2 x f32, serialized size 8. */
typedef struct igVec2f {
    igF32 x;
    igF32 y;
} igVec2f;

/* [PS2] name igVec3fMetaField; 3 x f32, serialized size 12. */
typedef struct igVec3f {
    igF32 x;
    igF32 y;
    igF32 z;
} igVec3f;

/* [PS2] name igVec4fMetaField; 4 x f32, serialized size 16. */
typedef struct igVec4f {
    igF32 x;
    igF32 y;
    igF32 z;
    igF32 w;
} igVec4f;

/* [PS2] name igVec4ucMetaField; 4 x u8, serialized size 4. Channel order is
 * not proven for GCNE7D (packed colour); the four-byte layout is what the
 * serializer guarantees. */
typedef struct igVec4uc {
    igU8 v[4];
} igVec4uc;

/* [PS2] name igMatrix44fMetaField; 16 x f32, serialized size 64.
 * Row-major vs column-major is not proven for GCNE7D; [U]. */
typedef struct igMatrix44f {
    igF32 m[4][4];
} igMatrix44f;

IG_STATIC_ASSERT(sizeof(igU8)  == 1, igu8);
IG_STATIC_ASSERT(sizeof(igU16) == 2, igu16);
IG_STATIC_ASSERT(sizeof(igU32) == 4, igu32);
IG_STATIC_ASSERT(sizeof(igU64) == 8, igu64);
IG_STATIC_ASSERT(sizeof(igF32) == 4, igf32);
IG_STATIC_ASSERT(sizeof(igF64) == 8, igf64);

IG_STATIC_ASSERT(sizeof(igVec2f)     == 8,  igvec2f_serialized_size);
IG_STATIC_ASSERT(sizeof(igVec3f)     == 12, igvec3f_serialized_size);
IG_STATIC_ASSERT(sizeof(igVec4f)     == 16, igvec4f_serialized_size);
IG_STATIC_ASSERT(sizeof(igVec4uc)    == 4,  igvec4uc_serialized_size);
IG_STATIC_ASSERT(sizeof(igMatrix44f) == 64, igmatrix44f_serialized_size);

IG_STATIC_ASSERT(IG_OFFSETOF(igVec3f, y) == 4,  igvec3f_y);
IG_STATIC_ASSERT(IG_OFFSETOF(igVec3f, z) == 8,  igvec3f_z);
IG_STATIC_ASSERT(IG_OFFSETOF(igVec4f, w) == 12, igvec4f_w);

#endif /* IG_TYPES_H */
