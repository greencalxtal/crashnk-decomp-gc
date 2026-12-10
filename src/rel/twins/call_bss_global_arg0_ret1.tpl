//@ reference: fn_1_3EBE4
// calls ${s2} on the pointer in ${s1} with 0 and returns 1
#include "rel/twins.h"
extern "C" char ${s1};
extern "C" void ${s2}(void* p, s32 n);
extern "C" s32 ${name}() {
    ${s2}(*(void**)&${s1}, 0);
    return 1;
}
