//@ reference: fn_1_1BB1E8
//@ pool_global: float_sinit_pad472_global
//@ pool: $s4 472
// 472 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[118];
#include "rel/float_statics.h"
