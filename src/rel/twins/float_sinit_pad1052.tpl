//@ reference: fn_1_187078
//@ pool_global: float_sinit_pad1052_global
//@ pool: $s4 1052
// 1052 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[263];
#include "rel/float_statics.h"
