//@ reference: fn_801DF614
#include "main/twins.h"
extern "C" int ${s1}(void*, void*, void*);
extern "C" int ${name}(void* self, void* a1, void* a2) {
    return ${s1}(*(void**)((char*)self + 0xa8), a1, a2);
}
