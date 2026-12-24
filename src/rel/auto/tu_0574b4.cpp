// REL unit .text 0x574B4..0x5760C (5 functions): player helpers. Stall
// counter reset, minimum protection time and the race progress fraction.
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct Car {
    u8 pad0[0x3E0];
    s32 mode;   // 0x3E0
    u8 pad1[0x490 - 0x3E4];
    f32 speed;  // 0x490
};

struct Drv {
    u8 pad0[0x2C];
    s32 lap;       // 0x2C, from 1
    f32 f30;       // 0x30
    f32 lapPart;   // 0x34
};

struct Ent {
    u8 pad0[0x78];
    Car* car;      // 0x78
    Drv* drv;      // 0x7C
    u8 pad80[0x14];
    s32 protect;   // 0x94
    u8 pad98[8];
    s32 hits;      // 0xA0
    s32 hitTime;   // 0xA4
    s32 hitCount;  // 0xA8
    u8 hitLatch;   // 0xAC
};

struct Game {
    u8 pad0[0x4C];
    s32 laps;  // 0x4C
};

extern "C" {
extern Game* lbl_1_bss_27C0;

void fn_1_946F4(Car* car);

void fn_1_574B4(Ent* self, s32 hits) {
    self->hits = hits;
    self->hitTime = -1000;
    u8 hit = 0;
    if (self->car->mode == 4 && self->car->speed > 0.0f) {
        hit = 1;
    }
    self->hitLatch = hit;
    self->hitCount = 0;
    fn_1_946F4(self->car);
}

void fn_1_5751C(Ent* self) {
    if (self->protect <= 0) {
        self->protect = 1000;
    }
}

f32 fn_1_57534(Ent* self) {
    return self->drv->f30;
}

f32 fn_1_57540(Ent* self) {
    return self->drv->lapPart;
}

// Fraction of the race done, 0..1.
f32 fn_1_5754C(Ent* self) {
    f32 v;
    if (lbl_1_bss_27C0->laps > 0) {
        v = ((f32)(self->drv->lap - 1) + self->drv->lapPart) / (f32)lbl_1_bss_27C0->laps;
    } else {
        v = self->drv->lapPart;
    }
    return MAX(MIN(v, 1.0f), 0.0f);
}
}
