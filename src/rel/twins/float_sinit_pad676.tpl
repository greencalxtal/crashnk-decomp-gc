//@ reference: fn_1_1E39B8
//@ pool_global: float_sinit_pad676_global
//@ pool: $s4 676
// 676 bytes of .bss ahead of the float statics: nothing references them
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
static unsigned long sUnknown[169];
#include "rel/float_statics.h"
