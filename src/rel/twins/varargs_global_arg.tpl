//@ reference: fn_1_42508
// calls the variadic fn_1_13A2DC with the second and third arguments and the
// address of ${s1}
#include "rel/twins.h"
extern "C" char ${s1};
extern "C" void fn_1_13A2DC(void* a, void* b, ...);
extern "C" void ${name}(void* a, void* b, void* c) {
    fn_1_13A2DC(b, c, &${s1});
}
