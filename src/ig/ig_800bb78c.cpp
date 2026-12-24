// Engine unit .text 0x800BB78C..0x800BB79C: fn_800BB78C tests r3 and r4 for
// null (cmplwi) and returns with r3 unchanged, so the caller reads the
// flags. C has no flags: the return value is r3, and the b test is dropped.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" void* fn_800BB78C(void* a, void* b) {
    (void)b;
    return a;
}
