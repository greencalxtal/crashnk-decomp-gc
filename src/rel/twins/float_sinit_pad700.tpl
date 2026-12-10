//@ reference: fn_1_E3764
//@ pool_global: float_sinit_pad700_global
//@ pool: $s4 700
// 700 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[175];
#include "rel/float_statics.h"
