//@ reference: fn_1_7F828
// Forwards the pointer at +0x14 of the object to ${s1}. The +0x14 variant of
// the DOL shape fwd_800095f0 (+0x8).
#include "rel/twins.h"
extern "C" int ${s1}(void*, void*, void*, void*, void*);
extern "C" int ${name}(void* self, void* a1, void* a2, void* a3, void* a4) {
    return ${s1}(*(void**)((char*)self + 0x14), a1, a2, a3, a4);
}
