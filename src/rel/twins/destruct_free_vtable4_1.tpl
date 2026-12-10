//@ reference: fn_1_144A54
// deleting a heap object: virtual destructor in the second slot (vtable
// pointer at +4), then its allocator at +0 frees it. The slot-1 variant of
// destruct_free_vtable4.tpl.
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction1* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
