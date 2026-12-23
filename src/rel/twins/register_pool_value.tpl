//@ reference: fn_1_1C3838
// registers an allocated value in a fixed pool: scan the entries from the
// end, return the value when it is already there, remember the last null
// slot, then fill it or append while the count is in 0..0xFFFF.
#include "rel/twins.h"

extern "C" void* ${s1}(void* self, void*, void*);

extern "C" void* ${name}(TwinRegisterPool* self, void* a1, void* a2) {
    void* value = ${s1}(self, a1, a2);
    s32 i;
    s32 slot = -1;
    s32 count = self->count;

    for (i = count - 1; i >= 0; i--) {
        if (self->items[i] == value)
            goto done;
        if (self->items[i] == 0)
            slot = i;
    }
    if (slot >= 0) {
        self->items[slot] = value;
    } else if (count >= 0 && count < 0x10000) {
        self->items[self->count++] = value;
    }
done:
    return value;
}
