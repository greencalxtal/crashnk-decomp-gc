//@ reference: fn_801A73A8
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void* ${s2};
extern "C" void ${name}(void* p, void* q) {
    if (!p) {
        ${s1} = 0;
        ${s2} = 0;
        return;
    }
    ${s1} = p;
    ${s2} = q;
}
