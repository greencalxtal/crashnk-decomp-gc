//@ reference: fn_1_30DB4
//@ pool: $s4 152
// 152 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[38];
#include "rel/float_statics.h"
