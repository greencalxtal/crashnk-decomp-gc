//@ reference: fn_1_AE878
// stores the allocator at +0 and clears the count at +4 (no items store).
#include "rel/twins.h"
extern "C" void* ${name}(TwinList* self, void* allocator) {
    self->allocator = allocator;
    self->count = 0;
    return self;
}
