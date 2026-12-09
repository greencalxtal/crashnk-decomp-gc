//@ reference: __sinit_rel_a451c_cpp
//@ pool: $s4 0
//@ pool_global: float_sinit_global
// nothing else in the unit is referenced: without this mwld dead-strips the
// initializer and its .ctors word
#pragma force_active on
#include "rel/float_statics.h"
