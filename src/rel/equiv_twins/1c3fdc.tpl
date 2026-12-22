//@ group: fn_1_1C3FDC
//@ reference: fn_1_1C3FDC
// 188 B, 3 copies. Register a returned id in the u32 table at +0x90 (count
// +0x94): ${s1}(self, ...) returns the id; scan the table backwards, return if
// the id is already there, remember the last empty slot; reuse that slot, else
// append while the count is non-negative and below 0x10000. Retail homes the
// 5th argument at 8(r1) before the call; here it is passed as the 5th
// parameter (same value, register r7 instead of the parameter save area).
#include "rel/twins.h"

struct Eq1C3FDCSelf {
    u8 pad0[0x90];
    u32* f90;   // 0x90 table
    int f94;    // 0x94 count
};

extern "C" {
u32 ${s1}(Eq1C3FDCSelf* self, void* a, void* b, void* c, void* d, void* e, void* f, void* g);
}

extern "C" void ${name}(Eq1C3FDCSelf* self, void* a4, void* a5, void* a6, void* a7, void* a8, void* a9, void* a10) {
    u32 id = ${s1}(self, a4, a5, a6, a7, a8, a9, a10);
    int count = self->f94;
    int idx = -1;
    for (int i = count - 1; i >= 0; i--) {
        u32 v = self->f90[i];
        if (v == id) {
            return;
        }
        if (v == 0) {
            idx = i;
        }
    }
    if (idx >= 0) {
        self->f90[idx] = id;
        return;
    }
    if (count < 0) {
        return;
    }
    if (count >= 0x10000) {
        return;
    }
    self->f90[self->f94] = id;
    self->f94 = self->f94 + 1;
}
