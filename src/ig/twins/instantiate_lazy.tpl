//@ reference: fn_8001F358
// Instantiate a class in a pool: fast path through the registered meta slot,
// slow path through the fallback that registers it (IG_INSTANTIATE_LAZY).
#include "ig/ig_twins.h"
IG_INSTANTIATE_LAZY(${name}, ${s1}, ${s3})
