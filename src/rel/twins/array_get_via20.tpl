//@ reference: fn_1_E92EC
// returns element i of the array at +0x10 of the object at +0x20.
#include "rel/twins.h"
struct TwinOuter20 {
    u8 pad0[0x20];
    TwinArray16* inner;     // 0x20
};
extern "C" s32 ${name}(TwinOuter20* o, s32 i) {
    return o->inner->items[i];
}
