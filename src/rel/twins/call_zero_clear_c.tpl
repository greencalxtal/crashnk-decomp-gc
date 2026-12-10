//@ reference: fn_1_1CD418
// calls ${s1} on the object with a zero argument, then clears the word at +0xC
#include "rel/twins.h"
extern "C" void ${s1}(void* object, s32 arg);
extern "C" void ${name}(s32* arg0) {
    ${s1}(arg0, 0);
    arg0[3] = 0;
}
