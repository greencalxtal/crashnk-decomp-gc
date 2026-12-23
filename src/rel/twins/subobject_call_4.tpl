//@ reference: fn_1_13B1BC
// Forwards the address of the subobject at +0x4 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}((char*)self + 0x4, a1);
}
