// ig unit (fn_8012FBE0..fn_8012FC9C): lazy lookup of an enum meta, and the time fields of a
// playback clock (+0x30 speed, +0x38 base ticks; 1 unit = 1 << 18 ticks).
#include "global.h"

extern "C" {
extern char lbl_8021CF18[];
extern void* lbl_80242118;
extern void* lbl_80242130;
extern const f64 lbl_801E7E80;
u32 fn_80054328(void* a, void* b, void* c, int n);
}

struct Clock {
    u8 _00[0x20];
    f64 speed;       // +0x20
    f64 start;       // +0x28
    f32 speedF;      // +0x30
    u8 _34[4];
    u64 startTicks;  // +0x38
};

extern "C" {
void* fn_8012FBE0() {
    char* base = lbl_8021CF18;
    if (lbl_80242118 == 0)
        lbl_80242118 = (void*)fn_80054328(base + 0x30, base + 0x18, base + 0x24, 3);
    return lbl_80242118;
}

void fn_8012FC3C(Clock* self, void* meta) {
    if (lbl_80242130 == meta) {
        self->speedF = (f32)self->speed;
        self->startTicks = (u64)(lbl_801E7E80 * self->start);
    }
}

u64 fn_8012FC9C(Clock* self, s64 ticks) {
    u64 scaled = (u64)((f32)(u32)(ticks >> 18) * self->speedF) << 18;
    return scaled + self->startTicks;
}
}
