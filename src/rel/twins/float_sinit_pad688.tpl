//@ reference: fn_1_100790
//@ pool_global: float_sinit_pad688_global
//@ pool: $s4 688
// 688 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[172];
#include "rel/float_statics.h"
