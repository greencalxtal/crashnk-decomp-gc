//@ reference: fn_800B3308
#include "main/twins.h"
extern "C" char ${s1}[];
extern "C" void ${s2}(void*, void*, int);
extern "C" void ${name}(void* unused, void* a) {
    ${s2}(a, ${s1}, 0x18);
}
