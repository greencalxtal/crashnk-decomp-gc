//@ reference: __sinit_rel_a48a0_cpp
//@ pool: $s4 12
//@ pool_global: float_sinit_pad12_global
// 12 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[3];
#include "rel/float_statics.h"
