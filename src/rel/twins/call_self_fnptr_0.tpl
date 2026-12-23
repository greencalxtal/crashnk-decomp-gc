//@ reference: fn_1_1BDDB4
// calls ${s2} with self, the address of ${s1} and 0
#include "rel/twins.h"
extern "C" void ${s1}();
extern "C" int ${s2}(void* self, void* cb, s32 n);
extern "C" int ${name}(void* self) {
    return ${s2}(self, (void*)${s1}, 0);
}
