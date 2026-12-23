//@ reference: fn_1_801E8
// forwards the pointer at +4 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*, void*);
extern "C" int ${name}(const void* self, void* a1, void* a2) {
    return ${s1}(*(void**)((char*)self + 4), a1, a2);
}
