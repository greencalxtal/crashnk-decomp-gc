//@ reference: fn_1_13CA10
// clears the word at +0, runs ${s1} and returns self
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" TwinObj0Ptr* ${name}(TwinObj0Ptr* s) {
    s->p = 0;
    ${s1}(s);
    return s;
}
