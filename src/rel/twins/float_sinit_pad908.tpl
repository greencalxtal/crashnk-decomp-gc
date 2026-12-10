//@ reference: fn_1_6D664
//@ pool: $s4 908
//@ pool_global: float_sinit_pad908_global
// 908 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[227];
#include "rel/float_statics.h"
