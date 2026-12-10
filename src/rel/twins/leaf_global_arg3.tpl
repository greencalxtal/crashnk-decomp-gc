//@ reference: fn_1_F960
// calls fn_1_13A368 with the third argument, the address of ${s1} and the
// fourth argument
#include "rel/twins.h"
extern "C" char ${s1};
extern "C" void fn_1_13A368(void* a, void* b, void* c);
extern "C" void ${name}(void* a, void* b, void* c, void* d) {
    fn_1_13A368(c, &${s1}, d);
}
