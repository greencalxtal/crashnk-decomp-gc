//@ reference: fn_1_1CD3F4
// calls ${s1}(self, 0)
#include "rel/twins.h"
extern "C" int ${s1}(void*, s32);
extern "C" int ${name}(void* self) {
    return ${s1}(self, 0);
}
