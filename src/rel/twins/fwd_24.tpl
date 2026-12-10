//@ reference: fn_1_80310
// Forwards the pointer at +0x24 of the object to ${s1}.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)((char*)self + 0x24));
}
