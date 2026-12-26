//@ reference: fn_1_A3E2C
#include "rel/twins.h"
extern "C" void* ${name}(TwinList* self, void* allocator) {
    self->allocator = allocator;
    self->count = 0;
    self->items = 0;
    return self;
}
