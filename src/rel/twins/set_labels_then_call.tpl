//@ reference: fn_1_236370
// object setup: three data labels stored at +0 behind repeated null tests,
// then, when the short count is positive, a call with the word at +4 and
// flag 0xB. Returns the object. rel/rel_240904.cpp is the same shape with
// 0x1A.
#include "rel/twins.h"
typedef short s16;
extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
void ${s4}(void* object, void* field, s32 flags);

void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        if (arg0 != 0) {
            *(void**)arg0 = &${s2};
            if (arg0 != 0) {
                *(void**)arg0 = &${s3};
            }
        }
        if ((s16)arg1 > 0) {
            ${s4}(arg0, *(void**)((char*)arg0 + 4), 0xb);
        }
    }
    return arg0;
}
}
