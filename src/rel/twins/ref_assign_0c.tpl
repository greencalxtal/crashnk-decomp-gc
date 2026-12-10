//@ reference: fn_1_40B98
// assigns a reference-counted pointer to the member at +0xC: adds a reference
// to the new object, releases the old one and stores
#include "rel/twins.h"

struct TwinObjC { void* vt; s32 count; };
struct TwinHolderC { char _00[0xC]; TwinObjC* ref; };
extern "C" void fn_800590E4(TwinObjC*);
extern "C" void ${name}(TwinHolderC* self, TwinObjC* b) {
    if (b)
        b->count++;
    TwinObjC* old = self->ref;
    if (old) {
        old->count--;
        if ((old->count & 0x7FFFFF) == 0)
            fn_800590E4(old);
    }
    self->ref = b;
}
