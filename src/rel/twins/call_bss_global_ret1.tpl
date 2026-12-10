//@ reference: fn_1_434A4
// calls ${s2} on the pointer in the global ${s1} and returns 1
#include "rel/twins.h"
extern "C" void* ${s1};
extern "C" void ${s2}(void* p);
extern "C" int ${name}() {
    ${s2}(${s1});
    return 1;
}
