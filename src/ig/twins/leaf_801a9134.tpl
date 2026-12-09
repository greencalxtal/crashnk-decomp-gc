//@ reference: fn_801A9134
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void* ${s2};
extern "C" void ${name}(void* a, void* b) {
    ${s1} = a;
    ${s2} = b;
}
