//@ reference: fn_1_216FA4
// Forwards the address of the subobject at +0xa4 to ${s1}.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}((char*)self + 0xa4);
}
