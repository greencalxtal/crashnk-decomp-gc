//@ reference: fn_1_1A81E8
// deleting a heap object: virtual destructor in the thirteenth slot (vtable
// pointer at +4), then its allocator at +0 frees it. The slot-12 variant of
// destruct_free_vtable4.tpl.
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction12* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
