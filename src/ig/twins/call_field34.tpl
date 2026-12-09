//@ reference: fn_80022C5C
// Pass the pointer stored at +0x34 of the object to a helper.
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)((char*)self + 0x34));
}
