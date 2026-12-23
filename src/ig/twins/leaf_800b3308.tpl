//@ reference: fn_800B3308
#include "main/twins.h"
extern "C" char ${s1}[];
extern "C" int ${s2}(void*, void*, int);
extern "C" int ${name}(void* unused, void* a) {
    return ${s2}(a, ${s1}, 0x18);
}
