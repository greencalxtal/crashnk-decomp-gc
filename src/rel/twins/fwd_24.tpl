//@ reference: fn_1_80310
// Forwards the pointer at +0x24 of the object to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}(*(void**)((char*)self + 0x24), a1);
}
