//@ reference: fn_1_7F828
// Forwards the pointer at +0x14 of the object to ${s1}. The +0x14 variant of
// the DOL shape fwd_800095f0 (+0x8).
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)((char*)self + 0x14));
}
