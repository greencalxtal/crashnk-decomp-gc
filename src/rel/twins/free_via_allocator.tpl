//@ reference: fn_1_F61C
// releases the object through ${s1} and returns it to the allocator at +0
// (vtable slot 0x2C)
#include "rel/twins.h"
extern "C" void ${s1}(void* self, s32 flags);
struct ${name}_Obj {
    TwinAllocator* allocator;   // 0x00
};
extern "C" void ${name}(${name}_Obj* self) {
    ${s1}(self, -1);
    self->allocator->free(self);
}
