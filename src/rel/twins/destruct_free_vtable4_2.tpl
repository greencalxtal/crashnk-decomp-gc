//@ reference: fn_1_C4E30
// deleting a heap object: virtual destructor in the third slot (vtable
// pointer at +4), then its allocator at +0 frees it. The slot-2 variant of
// destruct_free_vtable4.tpl.
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction2* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
