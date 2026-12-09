//@ reference: fn_80055B1C
// Two calls: a global helper, then a method on the object.
#include "main/twins.h"
extern "C" void ${s1}();
extern "C" void ${s2}(void*);
extern "C" void ${name}(void* self) {
    ${s1}();
    ${s2}(self);
}
