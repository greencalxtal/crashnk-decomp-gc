//@ reference: fn_1_E9428
// returns element i of the array at +0x10
#include "rel/twins.h"
extern "C" s32 ${name}(TwinArray16* s, s32 i) {
    return s->items[i];
}
