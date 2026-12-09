//@ reference: fn_800B0B5C
// Element load from a collection reached through a global pointer.
#include "main/twins.h"
#ifndef TWIN_COLL_GET_TYPES
#define TWIN_COLL_GET_TYPES
struct TwinSelfB { char _00[8]; s32 index; };
struct TwinCollB { char _00[8]; s32 count; char _08[4]; s32* items; };
#endif
extern "C" TwinCollB* ${s1};
extern "C" s32 ${name}(TwinSelfB* self) {
    TwinCollB* c = ${s1};
    return c->items[self->index];
}
