//@ reference: fn_1_14E85C
// calls ${s1} on self->f0 and self->f8, stores the returned pointer at
// self->f8->f10 and returns 0x22 (3 more copies).
#include "rel/twins.h"
extern "C" void* ${s1}(void* a, void* b);
extern "C" s32 ${name}(TwinStoreObj* self) {
    void* r = ${s1}(self->f0, self->f8);
    self->f8->f10 = r;
    return 0x22;
}
