//@ reference: fn_8004A974
// Assign a ref-counted pointer to a member: add a reference to the new one,
// release the old one, store.
#include "main/twins.h"
#ifndef TWIN_REF_ASSIGN_TYPES
#define TWIN_REF_ASSIGN_TYPES
struct TwinObjA { void* vt; s32 count; };
struct TwinHolderA { char _00[0x44]; TwinObjA* ref; };
#endif
extern "C" void ${s1}(TwinObjA*);
extern "C" void ${name}(TwinHolderA* self, TwinObjA* b) {
    if (b)
        b->count++;
    TwinObjA* old = self->ref;
    if (old) {
        old->count--;
        if ((old->count & 0x7FFFFF) == 0)
            ${s1}(old);
    }
    self->ref = b;
}
