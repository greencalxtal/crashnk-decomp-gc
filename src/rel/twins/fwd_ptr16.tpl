//@ reference: fn_1_860B4
// forwards the pointer at +0x10 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(const void* self) {
    return ${s1}(*(void**)((char*)self + 16));
}
