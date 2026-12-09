//@ reference: fn_801AB840
// Store two arguments into a global pair.
#include "main/twins.h"
#ifndef TWIN_GLOBAL_PAIR_TYPES
#define TWIN_GLOBAL_PAIR_TYPES
struct TwinPairG { void* a; void* b; };
#endif
extern "C" TwinPairG ${s1};
extern "C" void ${name}(void* a, void* b) {
    TwinPairG* g = &${s1};
    g->a = a;
    g->b = b;
}
