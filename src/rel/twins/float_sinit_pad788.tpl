//@ reference: fn_1_1DB4C0
//@ pool: $s4 788
// 788 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[197];
#include "rel/float_statics.h"
