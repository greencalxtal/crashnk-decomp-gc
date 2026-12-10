//@ reference: fn_1_1F6E88
// releases the global handle at ${s1} (refcount in the low 23 bits of +4,
// destroyed through ${s2}) and returns 1
#include "rel/twins.h"
extern "C" TwinRefObj* ${s1};
extern "C" void ${s2}(TwinRefObj*);
extern "C" int ${name}() {
    TwinRefObj* p = ${s1};
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) ${s2}(p);
        ${s1} = 0;
    }
    return 1;
}
