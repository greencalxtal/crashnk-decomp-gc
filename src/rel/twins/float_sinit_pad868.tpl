//@ reference: fn_1_1E7D50
//@ pool_global: float_sinit_pad868_global
//@ pool: $s4 868
// 868 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[217];
#include "rel/float_statics.h"
