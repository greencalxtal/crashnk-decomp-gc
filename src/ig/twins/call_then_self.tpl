//@ reference: fn_80055B1C
// Two calls: a global helper, then a method on the object.
#include "main/twins.h"
extern "C" void ${s1}(void*, void*);
extern "C" int ${s2}(void*);
extern "C" int ${name}(void* self, void* a1) {
    ${s1}(self, a1);
    return ${s2}(self);
}
