//@ reference: fn_1_F717C
//@ pool: $s4 936
// 936 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[234];
#include "rel/float_statics.h"
