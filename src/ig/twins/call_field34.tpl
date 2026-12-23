//@ reference: fn_80022C5C
// Pass the pointer stored at +0x34 of the object to a helper.
#include "main/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(void* self) {
    return ${s1}(*(void**)((char*)self + 0x34));
}
