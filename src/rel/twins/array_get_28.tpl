//@ reference: fn_1_25AC08
// returns element i of the array at +0x28.
#include "rel/twins.h"
struct TwinArray28 {
    u8 pad0[0x28];
    s32* items;             // 0x28
};
extern "C" s32 ${name}(TwinArray28* s, s32 i) {
    return s->items[i];
}
