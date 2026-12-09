//@ reference: fn_80023760
// instance creation of a class with a 5-deep vtable chain, instance size
// 0x14 (the IG_CREATE5 shape of include/ig/ig_twins.h)
#include "ig/ig_twins.h"
IG_CREATE5(${name}, 0x14, ${s3}, ${s4}, ${s5}, ${s6}, ${s7})
