// REL unit .text 0x26364..0x26394 (from tu_026364), .ctors 0x80..0x84,
// .bss 0x84C8..0x84E4.
//
// The TU's static initializer: three file-static floats with dynamic
// initializers from MSL's <float.h> limits. Retail's .bss pool puts them at
// +0x10 (16 bytes of other statics ahead of them); the pad12 variant of
// float_sinit (e.g. rel_a48a0.cpp) at +0xC, rel_fb74.cpp at +0x1C0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on

// 16 bytes of .bss ahead of the float statics: nothing in .text references
// them, but retail's pool puts the floats at +0x10.
static unsigned long sUnknown[4];

#include "rel/float_statics.h"
