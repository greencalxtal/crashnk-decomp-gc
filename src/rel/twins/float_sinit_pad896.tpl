//@ reference: fn_1_1FA4F4
//@ pool_global: float_sinit_pad896_global
//@ pool: $s4 896
// 896 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[224];
#include "rel/float_statics.h"
