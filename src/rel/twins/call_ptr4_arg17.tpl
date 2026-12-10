//@ reference: fn_1_25A330
// calls ${s1} with this object, the pointer at +4 and 0x11.
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*, s32);
extern "C" void ${name}(TwinObj4Ptr* s) {
    ${s1}(s, s->p, 0x11);
}
