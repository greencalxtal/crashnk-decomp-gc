//@ reference: fn_1_65C60
// deleting a heap object: the allocator at +0 is read before the virtual
// destructor (first slot, vtable pointer at +4) and frees the object after
// it. Variant of destruct_hoisted_alloc_free (destructor slot +0x0C).
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction* self) {
    TwinAllocator* allocator = self->allocator;
    self->destruct(-1);
    allocator->free(self);
}
