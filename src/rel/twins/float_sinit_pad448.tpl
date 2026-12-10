//@ reference: fn_1_FB74
//@ pool: $s4 448
//@ pool_global: float_sinit_pad448_global
// 448 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[112];
#include "rel/float_statics.h"
