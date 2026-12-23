//@ reference: fn_1_12CCF4
// Forwards the address of the subobject at +0x694 to ${s1}.
#include "rel/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(void* self) {
    return ${s1}((char*)self + 0x694);
}
