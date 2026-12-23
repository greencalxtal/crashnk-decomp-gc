//@ reference: fn_1_2965BC
// calls ${s1} with this object, the pointer at +4 and 0x10.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*, s32);
extern "C" int ${name}(TwinObj4Ptr* s) {
    return ${s1}(s, s->p, 0x10);
}
