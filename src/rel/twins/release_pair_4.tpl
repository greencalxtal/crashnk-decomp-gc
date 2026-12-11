//@ reference: fn_1_27608C
// releases a pointer in four nested null checks (one call through ${s1})
// and then its short flags; returns the pointer
#include "rel/twins.h"
extern "C" void* ${s1}(void* p, short flags);
extern "C" void fn_1_236F64(void* p, int a, int b);
extern "C" s32 ${name}(s32 arg0, short arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    ${s1}((void*)arg0, 0);
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64((void*)arg0, 0xC, 0xE);
        }
    }
    return arg0;
}
