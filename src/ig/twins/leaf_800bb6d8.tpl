//@ reference: fn_800BB6D8
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void ${s2}(void*);
extern "C" void ${name}() {
    ${s2}(${s1});
}
