//@ reference: fn_8003A710
// Clear a ref pointer, then add a reference if one is set.
#include "main/twins.h"
#ifndef TWIN_REF_CLEAR_TYPES
#define TWIN_REF_CLEAR_TYPES
struct TwinRefObj { char _00[4]; s32 count; };
#endif
extern "C" void ${name}(TwinRefObj** self) {
    *self = 0;
    if (*self)
        (*self)->count++;
}
