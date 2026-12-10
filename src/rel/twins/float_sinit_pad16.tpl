//@ reference: fn_1_26364
//@ pool: $s4 16
//@ pool_global: float_sinit_pad16_global
// 16 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[4];
#include "rel/float_statics.h"
