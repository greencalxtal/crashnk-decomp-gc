//@ reference: fn_1_8605C
// calls ${s1} with the pointer at +0x10 and the second and third arguments
#include "rel/twins.h"
extern "C" int ${s1}(void* p, void* a, void* b);
extern "C" int ${name}(TwinObj10Ptr* s, void* a, void* b, void* c) {
    return ${s1}(s->p, b, c);
}
