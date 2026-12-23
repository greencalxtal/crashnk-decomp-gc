//@ reference: fn_1_8004C
// Forwards the pointer at +0x38 of the object to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*, void*, void*);
extern "C" int ${name}(void* self, void* a1, void* a2, void* a3) {
    return ${s1}(*(void**)((char*)self + 0x38), a1, a2, a3);
}
