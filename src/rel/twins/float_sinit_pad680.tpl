//@ reference: fn_1_1D4ABC
//@ pool: $s4 680
// 680 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[170];
#include "rel/float_statics.h"
