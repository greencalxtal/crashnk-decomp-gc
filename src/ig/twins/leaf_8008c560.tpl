//@ reference: fn_8008C560
#include "main/twins.h"
extern "C" void ${s1}(void*, void*);
extern "C" void ${name}(void* self, void* a) {
    ${s1}(a, *(void**)((char*)self + 0xC));
}
