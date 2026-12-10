//@ reference: fn_1_23FD1C
//@ cflags: speed
// searches the container's item array for the first item whose virtual method
// at vtable +0xC returns non-null, and returns that result (6 more copies).
// The copies (and fn_1_23FD1C) were built with `~~opt speed` (-O4,p): with
// plain -O4 mwcc calls _savegpr_28 instead of inlining the r28-r31 saves the
// retail prologue has.
#include "rel/twins.h"

extern "C" void* ${name}(TwinFindContainer* self, void* a, void* b) {
    TwinFindEntry** it = self->items;
    while (it < self->items + self->count) {
        void* r = (*it)->find(a, b);
        if (r != 0)
            return r;
        it++;
    }
    return 0;
}
