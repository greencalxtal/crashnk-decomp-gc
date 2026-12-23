//@ reference: fn_8016A450
// Forwards the pointer at +0x8 of the object to ${s1} and passes r4/r5 through
// unchanged (retail never writes them). Three-argument form of fwd_800095f0.
#include "main/twins.h"
extern "C" void ${s1}(void*, void*, void*);
extern "C" void ${name}(void* self, void* a, void* b) {
    ${s1}(*(void**)((char*)self + 0x8), a, b);
}
