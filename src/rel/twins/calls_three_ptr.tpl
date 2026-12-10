//@ reference: fn_1_ACF34
// runs three functions on the pointer at +0
#include "rel/twins.h"
extern "C" void ${s1}(void* p);
extern "C" void ${s2}(void* p);
extern "C" void ${s3}(void* p);
extern "C" void ${name}(TwinObj0Ptr* s) {
    ${s1}(s->p);
    ${s2}(s->p);
    ${s3}(s->p);
}
