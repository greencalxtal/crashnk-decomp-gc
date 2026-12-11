//@ group: fn_1_1C4154
//@ reference: fn_1_1C4154
// 196 B, 2 copies. Registration into the +0x90 array with count at +0x94:
// the id comes from the engine call that receives all seven register
// arguments; the array is scanned downward from count-1 remembering the
// lowest empty slot, an equal id returns at once, and the id either fills
// that slot or is appended while the count is below 0x10000. The two stack
// arguments are copied to dead locals.
#include "rel/twins.h"

struct Eq1C4154Self {
    char pad[0x90];
    u32* f90;   // 0x90
    s32 f94;    // 0x94
};

extern "C" {
extern u32 ${s1}(void* self, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
}

extern "C" void ${name}(Eq1C4154Self* self, u32 a, u32 b, u32 c, u32 d,
                        u32 e, u32 f, u32 g, u32 h, u32 i) {
    u32 id = ${s1}(self, a, b, c, d, e, f, g);
    s32 n = self->f94;
    s32 freeIdx = -1;
    for (s32 j = n - 1; j >= 0; j--) {
        u32 entry = self->f90[j];
        if (entry == id) {
            return;
        }
        if (entry == 0) {
            freeIdx = j;
        }
    }
    if (freeIdx >= 0) {
        self->f90[freeIdx] = id;
    } else if (n >= 0 && n < 0x10000) {
        self->f90[n] = id;
        self->f94 = n + 1;
    }
}
