//@ reference: fn_8008C560
#include "main/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a) {
    return ${s1}(a, *(void**)((char*)self + 0xC));
}
