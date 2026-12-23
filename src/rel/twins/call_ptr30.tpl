//@ reference: fn_1_811B8
// calls ${s1} on the pointer at +0x30
#include "rel/twins.h"
extern "C" int ${s1}(void* p, void*);
extern "C" int ${name}(const TwinObj30Ptr* s, void* a1) {
    return ${s1}(s->p, a1);
}
