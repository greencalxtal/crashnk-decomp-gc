// main_rel unit .text 0x79104-0x79430
// The three difficulty factors, each limited to [0, 1]: smoothed race place,
// hit count and number of recent hits.
#include "dolphin/types.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct Car {
    u8 pad0[0x170];
    u32 hitTimes[64];  // 0x170
    u8 pad270[4];
    u32 hitCount;      // 0x274
};

struct Difficulty {
    u8 pad0[0x14];
    u32 time;             // 0x14
    u32 unk18;
    u32 step;             // 0x1C
    u8 pad20[4];
    f32 place;            // 0x24
    u8 pad28[4];
    f32 smoothing;        // 0x2C
    f32 hitTable[64];     // 0x30
    u8 pad130[4];
    f32 recentTable[64];  // 0x134
    u32 window;           // 0x234
};

extern "C" s32 fn_1_57474(void* o);
extern "C" s32 fn_1_794B0(void* self);

static inline s32 countRecent(Car* car, u32 since) {
    s32 n = 0;
    for (s32 i = 63; i >= 0; i--) {
        if (car->hitTimes[i] > since) {
            n++;
        }
    }
    return n;
}

extern "C" f32 fn_1_79104(Difficulty* self, Car* car) {
    s32 place = car == 0 ? 1 : fn_1_57474(car);
    self->place = (1.0f - self->smoothing) * self->place + self->smoothing * (f32)place;
    s32 count = fn_1_794B0(self);
    f32 v = count == 8 ? ((f32)count - self->place) / ((f32)count - 1.0f) : 0.0f;
    return MAX(MIN(v, 1.0f), 0.0f);
}

extern "C" f32 fn_1_79234(Difficulty* self, Car* car) {
    f32 v;
    if (car == 0) {
        v = 0.0f;
    } else {
        u32 n = car->hitCount;
        v = self->hitTable[MAX(MIN(n, 63u), 0u)];
    }
    return MAX(MIN(v, 1.0f), 0.0f);
}

extern "C" f32 fn_1_792CC(Difficulty* self, Car* car) {
    f32 v;
    if (car == 0) {
        v = 0.0f;
    } else {
        u32 now = self->time - self->step;
        u32 since = now > self->window ? now - self->window : 0;
        v = self->recentTable[MAX(MIN(countRecent(car, since), 63), 0)];
    }
    return MAX(MIN(v, 1.0f), 0.0f);
}
