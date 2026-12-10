//@ reference: fn_1_851A4
// deleting a heap object: the allocator at +0 is read before the virtual
// destructor (second slot, vtable pointer at +4) and frees the object after it
#include "rel/twins.h"
extern "C" void ${name}(TwinOwnedAction1* self) {
    TwinAllocator* allocator = self->allocator;
    self->destruct(-1);
    allocator->free(self);
}
