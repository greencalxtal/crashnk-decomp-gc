//@ reference: fn_1_212E0
// destructor helper without a vtable store: calls ${s1} with flags 0 on the
// object, then frees it through ${s2} when the count (a short) is positive
#include "rel/twins.h"
extern "C" void ${s1}(void*, s32);
extern "C" void ${s2}(void*);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        ${s1}(arg0, 0);
        if ((short)arg1 > 0) {
            ${s2}(arg0);
        }
    }
    return arg0;
}
