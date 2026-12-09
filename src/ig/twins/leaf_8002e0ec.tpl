//@ reference: fn_8002E0EC
#include "main/twins.h"
extern "C" char ${s1}[];
extern "C" void ${s2}(void*, void*);
extern "C" int ${name}(void* a) {
    ${s2}(a, ${s1});
    return 1;
}
