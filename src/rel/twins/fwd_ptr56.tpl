//@ reference: fn_1_80004
// forwards the pointer at +0x38 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*, void*, void*);
extern "C" int ${name}(const void* self, void* a1, void* a2, void* a3) {
    return ${s1}(*(void**)((char*)self + 56), a1, a2, a3);
}
