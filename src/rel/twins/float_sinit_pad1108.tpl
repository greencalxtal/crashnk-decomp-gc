//@ reference: fn_1_E8D58
//@ pool: $s4 1108
// 1108 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[277];
#include "rel/float_statics.h"
