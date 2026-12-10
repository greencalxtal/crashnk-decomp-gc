//@ reference: fn_1_1F26C4
// calls ${s1} on the subobject at +0x4c, then ${s2} with (self, name)
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${s2}(void*, void*);
extern "C" void ${name}(void* self, void* name) {
    ${s1}((char*)self + 0x4c);
    ${s2}(self, name);
}
