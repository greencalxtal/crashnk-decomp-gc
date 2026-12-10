//@ reference: fn_1_2A4890
// Sets the word at +0 to ${s1}, runs ${s2} (flag 0), then when the count (a
// short) is positive calls ${s3} with the object, its word at +4 and flag 0xD.
// Returns the object.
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
            ${s3}(arg0, *(void**)((char*)arg0 + 4), 0xd);
        }
    }
    return arg0;
}
}
