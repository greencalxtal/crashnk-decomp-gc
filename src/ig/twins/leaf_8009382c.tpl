//@ reference: fn_8009382C
#include "main/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}((char*)self + 0xC, a1);
}
