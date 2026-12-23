//@ reference: fn_8006BE44
#include "main/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}(*(void**)((char*)self + 0x10), a1);
}
