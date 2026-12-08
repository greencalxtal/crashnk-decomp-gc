#ifndef REL_FLOAT_STATICS_H
#define REL_FLOAT_STATICS_H

// Header-level file statics shared by most game (REL) translation units.
//
// 585 of the REL's 604 static initializers copy FLT_EPSILON, FLT_MAX and
// FLT_MIN into a 12-byte, 8-aligned .bss block. That is what mwcc emits for
// three file-static floats with dynamic initializers: MSL's <float.h> spells
// the limits as loads through the int arrays __float_epsilon/__float_max/
// __float_min (DOL .sdata 0x80297388/84/80), so they are not constants.
// Every TU that includes this header gets its own copy and its own
// __sinit_<file>_cpp + .ctors entry, emitted after the TU's last function.
//
// Codegen notes (GC/2.7, cflags_rel):
// - Three separate statics are required. A struct or array of three floats
//   (with or without a constructor) makes mwcc fuse the base address into
//   an stfsu; separate statics are pooled as `...bss.0` and addressed with
//   lis/addi, as in retail.
// - The original header and variable names are unknown; these are
//   placeholders.

#ifdef __cplusplus
extern "C" {
#endif
extern int __float_min[];
extern int __float_max[];
extern int __float_epsilon[];
#ifdef __cplusplus
}
#endif

static float sFloatEpsilon = *(float*)__float_epsilon;
static float sFloatMax = *(float*)__float_max;
static float sFloatMin = *(float*)__float_min;

#endif
