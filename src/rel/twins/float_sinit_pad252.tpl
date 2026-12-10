//@ reference: fn_1_674B0
//@ pool: $s4 252
// 252 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[63];
#include "rel/float_statics.h"
