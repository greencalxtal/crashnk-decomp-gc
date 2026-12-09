//@ reference: fn_800B0D1C
// Bounds-checked store into a collection reached through a global pointer.
#include "main/twins.h"
#ifndef TWIN_COLL_STORE_TYPES
#define TWIN_COLL_STORE_TYPES
struct TwinSelf { char _00[8]; s32 index; };
struct TwinColl { char _00[8]; s32 count; char _08[4]; s32* items; };
#endif
extern "C" TwinColl* ${s1};
extern "C" void ${name}(TwinSelf* self, s32 value) {
    s32 index = self->index;
    TwinColl* c = ${s1};
    if (c->count == 0) return;
    if (index < 0) return;
    if (index >= c->count) return;
    c->items[index] = value;
}
