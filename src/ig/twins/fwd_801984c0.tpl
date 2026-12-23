//@ reference: fn_801984C0
#include "main/twins.h"
extern "C" int ${s1}(void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" int ${name}(void* self, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7) {
    return ${s1}(*(void**)((char*)self + 0x4), a1, a2, a3, a4, a5, a6, a7);
}
