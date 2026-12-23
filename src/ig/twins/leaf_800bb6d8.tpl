//@ reference: fn_800BB6D8
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" int ${s2}(void*, void*, void*, void*);
extern "C" int ${name}(void* a0, void* a1, void* a2, void* a3) {
    return ${s2}(${s1}, a1, a2, a3);
}
