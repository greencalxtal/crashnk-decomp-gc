//@ reference: fn_1_D5C0C
// calls ${s1} on the pointer at +0x10, then ${s2} on the second argument
#include "rel/twins.h"
extern "C" void ${s1}(void* p);
extern "C" void ${s2}(void* p);
extern "C" void ${name}(TwinObj10Ptr* s, void* q) {
    ${s1}(s->p);
    ${s2}(q);
}
