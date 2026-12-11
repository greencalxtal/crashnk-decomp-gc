//@ reference: fn_1_1AE18C
// destroys the elements of the array at *arg0 through ${s1}, frees it through
// ${s2} and clears it
#include "rel/twins.h"
extern "C" void ${s1}(void* obj, s32 flags);
extern "C" void ${s2}(void* ptr);
extern "C" void ${name}(void** arg0, s32 arg1) {
    if (*arg0 != 0) {
        for (s32 i = arg1 - 1; i >= 0; i--) {
            ${s1}(((void**)*arg0)[i], -1);
        }
        ${s2}(*arg0);
        *arg0 = 0;
    }
}
