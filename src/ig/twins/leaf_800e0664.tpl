//@ reference: fn_800E0664
#include "main/twins.h"
struct O { char _00[4]; int count; };
extern "C" void ${name}(void** a, void* b) {
    *a = *(void**)((char*)b + 0xC);
    O* o = (O*)*a;
    if (o)
        o->count++;
}
