//@ reference: fn_1_A6070
#include "rel/twins.h"
extern "C" void ${name}(TwinAction* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
