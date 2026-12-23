//@ reference: fn_1_1040C
// Forwards the address of the subobject at +0x64 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* self, void* a1) {
    return ${s1}((char*)self + 0x64, a1);
}
