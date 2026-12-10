//@ reference: fn_1_4CC78
//@ pool: $s4 628
// 628 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[157];
#include "rel/float_statics.h"
