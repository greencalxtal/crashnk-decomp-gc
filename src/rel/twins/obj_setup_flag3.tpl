//@ reference: fn_1_7C70
// object setup: sets the word at +0 to a data label, runs ${s2} with flag 0,
// then, when the short count is positive, calls ${s3} with the object, its
// word at +4 and flag 0x3. Returns the object. Variant of rel_9a4e4 (0x11).
#include "rel/twins.h"
extern "C" {
extern char ${s1};
void ${s2}(void* object, s32 flags);
void ${s3}(void* object, void* field, s32 flags);

void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        ${s2}(arg0, 0);
        if ((short)arg1 > 0) {
            ${s3}(arg0, *(void**)((char*)arg0 + 4), 3);
        }
    }
    return arg0;
}
}
