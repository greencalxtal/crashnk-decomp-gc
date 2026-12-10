//@ reference: fn_1_65CE0
//@ pool: $s4 36
// 36 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[9];
#include "rel/float_statics.h"
