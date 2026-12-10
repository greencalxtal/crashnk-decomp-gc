//@ reference: fn_1_12B4C
// Releases a global reference-counted handle: decrement, free at zero, then
// clear the global. The store sits after the if, so the global is cleared even
// when it was already null (rel_1dcfe8 keeps the store inside the if).
#include "rel/twins.h"
extern "C" TwinRefObj* ${s1};
extern "C" void ${s2}(TwinRefObj*);
extern "C" void ${name}(void) {
    TwinRefObj* p = ${s1};
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) ${s2}(p);
    }
    ${s1} = 0;
}
