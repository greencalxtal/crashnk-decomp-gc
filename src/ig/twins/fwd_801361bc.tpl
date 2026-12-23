//@ reference: fn_801361BC
#include "main/twins.h"
extern "C" void ${s1}(void*, void*, void*);
extern "C" void ${name}(void* self, void* a, void* b) {
    ${s1}(*(void**)((char*)self + 0x1c), a, b);
}
