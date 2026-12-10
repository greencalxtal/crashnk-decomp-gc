//@ reference: fn_1_29710C
// object setup: a data label stored at +0, an init call with flag 0, then,
// when the short count is positive, a call with the word at +4 and flag 0.
// Returns the object. rel_9a4e4 is the same shape with 0x11.
#include "rel/twins.h"
typedef short s16;
extern "C" {
extern char ${s1};
void ${s2}(void* object, s32 flags);
void ${s3}(void* object, void* field, s32 flags);

void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        ${s2}(arg0, 0);
        if ((s16)arg1 > 0) {
            ${s3}(arg0, *(void**)((char*)arg0 + 4), 0);
        }
    }
    return arg0;
}
}
