//@ reference: fn_1_EFAC
// destructor helper without a vtable store: calls ${s1} on the object, then
// frees it through ${s2} when the count (a short) is positive; returns it
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${s2}(void*);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        ${s1}(arg0);
        if ((short)arg1 > 0) {
            ${s2}(arg0);
        }
    }
    return arg0;
}
