//@ reference: fn_801361BC
#include "main/twins.h"
extern "C" int ${s1}(void*, void*, void*);
extern "C" int ${name}(void* self, void* a, void* b) {
    return ${s1}(*(void**)((char*)self + 0x1c), a, b);
}
