//@ reference: fn_1_DF93C
// creation helper: calls ${s1} with (self, a, b, 0x1f), stores ${s2} at +4
// and returns self. Variant of create4_arg42 (0x2a).
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*, void*, int);
extern "C" char ${s2};
extern "C" void* ${name}(void* arg0, void* arg1, void* arg2) {
    ${s1}(arg0, arg1, arg2, 0x1f);
    *(void**)((char*)arg0 + 4) = &${s2};
    return arg0;
}
