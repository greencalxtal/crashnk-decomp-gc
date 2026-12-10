//@ reference: fn_1_A1E2C
//@ pool: $s4 860
// 860 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[215];
#include "rel/float_statics.h"
