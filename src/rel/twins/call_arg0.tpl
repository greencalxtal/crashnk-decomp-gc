//@ reference: fn_1_1CD3F4
// calls ${s1}(self, 0)
#include "rel/twins.h"
extern "C" void ${s1}(void*, s32);
extern "C" void ${name}(void* self) {
    ${s1}(self, 0);
}
