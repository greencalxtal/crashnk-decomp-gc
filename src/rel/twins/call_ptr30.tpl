//@ reference: fn_1_811B8
// calls ${s1} on the pointer at +0x30
#include "rel/twins.h"
extern "C" void ${s1}(void* p);
extern "C" void ${name}(const TwinObj30Ptr* s) {
    ${s1}(s->p);
}
