//@ reference: fn_1_1DCFE8
// Releases a global reference-counted handle: decrement, free at zero, then
// clear the global inside the if (release_global_after.tpl is the variant
// with the store after it).
#include "rel/twins.h"
extern "C" TwinRefObj* ${s1};
extern "C" void ${s2}(void*);
extern "C" void ${name}(void) {
    TwinRefObj* p = ${s1};
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) ${s2}(p);
        ${s1} = 0;
    }
}
