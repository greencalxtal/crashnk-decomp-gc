//@ reference: fn_1_A451C
#include "rel/twins.h"
extern "C" void ${name}(TwinOwned* self) {
    self->allocator->free(self);
}
