//@ reference: fn_8003AD74
// Store a handler into a class meta object slot at +0x40.
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void ${s2}();
extern "C" void ${name}() {
    void* meta = ${s1};
    *(void**)((char*)meta + 0x40) = (void*)${s2};
}
