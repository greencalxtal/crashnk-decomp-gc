//@ reference: fn_1_130AAC
// copies a 3-float vector into the field at +0x28 (3 more copies).
#include "rel/twins.h"

extern "C" void ${name}(TwinVec3At28* self, const TwinVec3* src) {
    self->v = *src;
}
