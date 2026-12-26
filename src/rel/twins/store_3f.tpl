//@ reference: fn_1_10484
// stores the three float arguments at +0, +4 and +8 of the object.
#include "rel/twins.h"
struct TwinVec3f {
    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};
extern "C" void* ${name}(TwinVec3f* dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
    return dst;
}
