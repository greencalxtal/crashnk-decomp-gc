//@ reference: fn_1_1E41B4
//@ pool: $s4 864
// 864 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[216];
#include "rel/float_statics.h"
