//@ reference: fn_1_8004C
// Forwards the pointer at +0x38 of the object to ${s1}.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)((char*)self + 0x38));
}
