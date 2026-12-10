//@ reference: fn_1_1C5310
//@ pool: $s4 1120
// 1120 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[280];
#include "rel/float_statics.h"
