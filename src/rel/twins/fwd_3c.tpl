//@ reference: fn_1_1BFEA8
// Forwards the pointer at +0x3c of the object to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(void* self) {
    return ${s1}(*(void**)((char*)self + 0x3c));
}
