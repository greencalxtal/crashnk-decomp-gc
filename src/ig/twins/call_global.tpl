//@ reference: fn_80056AE8
// Pass an object and the engine globals to a helper.
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" int ${s2}(void*, void*);
extern "C" int ${name}(void* self) {
    return ${s2}(${s1}, self);
}
