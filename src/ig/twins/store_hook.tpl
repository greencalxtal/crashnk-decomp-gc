//@ reference: fn_80020E48
// Field initialiser: store a function into the class meta object at +0x3C.
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void ${s2}();
extern "C" void ${name}() {
    *(void**)((char*)${s1} + 0x3C) = (void*)${s2};
}
