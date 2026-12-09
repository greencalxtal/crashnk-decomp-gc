// REL unit .text 0xC084..0xC0D8: delete a heap object whose allocator is at
// +0 and whose first virtual function (slot 0x08 of the vtable at +4) is the
// destructor. 356 copies in the REL (src/rel/twins/destruct_free_vtable4.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void fn_1_C084(TwinOwnedAction* self) {
    self->destruct(-1);
    self->allocator->free(self);
}
