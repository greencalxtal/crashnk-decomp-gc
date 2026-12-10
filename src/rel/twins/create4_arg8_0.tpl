//@ reference: fn_1_E0A84
// creation helper: calls ${s1} with (self, a, 8, 0), stores ${s2} at +4 and
// returns self
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*, int, int);
extern "C" char ${s2};
extern "C" void* ${name}(void* arg0, void* arg1) {
    ${s1}(arg0, arg1, 8, 0);
    *(void**)((char*)arg0 + 4) = &${s2};
    return arg0;
}
