//@ reference: fn_1_EA2C4
//@ pool: $s4 924
//@ pool_global: float_sinit_pad924_global
// 924 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[231];
#include "rel/float_statics.h"
