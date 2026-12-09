//@ reference: fn_1_C084
// deleting a heap object: virtual destructor (first slot, vtable pointer at
// +4), then its allocator at +0 frees it
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
