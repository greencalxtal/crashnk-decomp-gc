//@ reference: fn_1_1D7AA8
// releases a refcounted object: child teardown first, then the owner's own
// flags; returns the pointer
#include "rel/twins.h"
extern "C" void* ${s1}(void* p, short flags);
extern "C" void ${s2}(void* p, int a, int b);
extern "C" s32 ${name}(s32 arg0, short arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                ${s1}((void*)arg0, 0);
            }
        }
        if (arg1 > 0) {
            ${s2}((void*)arg0, 0xC, 0xE);
        }
    }
    return arg0;
}
