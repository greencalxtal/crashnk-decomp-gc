//@ reference: fn_1_F774
// deleting a heap object: virtual destructor in the fourteenth slot (vtable
// pointer at +4), then its allocator at +0 frees it. The slot-13 variant of
// destruct_free_vtable4.tpl.
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction13* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
