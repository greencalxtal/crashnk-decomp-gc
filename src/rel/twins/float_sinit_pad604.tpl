//@ reference: fn_1_23F230
//@ pool: $s4 604
// 604 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[151];
#include "rel/float_statics.h"
