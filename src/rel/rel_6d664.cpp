// REL unit .text 0x6D664..0x6D694 (from tu_06c918), .ctors 0x16C..0x170,
// .bss 0x178A0..0x17C38.
//
// The TU's static initializer: three file-static floats with dynamic
// initializers from MSL's <float.h> limits. Retail's .bss pool puts them at
// +0x38C (908 bytes of other statics ahead of them); the pad12 variant of
// float_sinit (e.g. rel_a48a0.cpp) at +0xC.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on

// 908 bytes of .bss ahead of the float statics: nothing in .text references
// them, but retail's pool puts the floats at +0x38C.
static unsigned long sUnknown[227];

#include "rel/float_statics.h"
