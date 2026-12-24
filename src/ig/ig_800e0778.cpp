// ig unit .text 0x800E0778-0x800E07B8: capability value of the visual context
// held by igVisualContextCapabilityManager (+0x8), 0 without a context.
#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

struct CapabilityManager {
    igU8 _00[8];
    igObjectVt* context;  // 0x8
};

extern "C" igS32 fn_800E0778(CapabilityManager* self, igS32 capability) {
    igObjectVt* context = self->context;
    if (!context)
        return 0;
    return (igS32)context->v0x088((void*)capability);
}
