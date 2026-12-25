// main_rel unit .text 0x76D0C-0x771C4: AI item choice weighted by difficulty.
// fn_1_76D0C loads the weight tables from the reader, fn_1_76EF0 scales them for
// one kart and draws an item index (1..20, 0 = none).
typedef signed long s32;
typedef unsigned char u8;
typedef float f32;

struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 range(f32 max);  // 0x20
};
struct Weights {
    u8 pad0[8];
    u8 loaded;   // 0x8
    u8 enabled;  // 0x9
    u8 pad1[2];
    Rng* rng;              // 0xC
    f32 base[20];          // 0x10
    f32 byPlace[20][8];    // 0x60
    f32 byProgress[20][20];  // 0x2E0
    f32 nearDistSq;        // 0x920
    f32 behind[20];        // 0x924
    f32 ahead[20];         // 0x974
    f32 close[20];         // 0x9C4
};
struct Kart {
    u8 pad0[0x10];
    f32 x, y, z;  // 0x10
    u8 pad1[0x158 - 0x1C];
    Kart* target;  // 0x158
};

extern "C" void* lbl_1_bss_E78;
extern "C" f32 lbl_1_rodata_14910;  // 0.0f
extern "C" f32 lbl_1_rodata_14914;  // 0.99f
extern "C" f32 lbl_1_rodata_14918;  // 20.0f
extern "C" f32 lbl_1_rodata_1491C;  // 0.0000005f
extern "C" char* fn_1_771C4();
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" s32 fn_1_75AC4(void* self);
extern "C" s32 fn_1_75BA4(void* self);
extern "C" s32 fn_1_57474(void* o);
extern "C" f32 fn_1_5754C(void* p);

typedef void (*FnSet)(void*, void*);
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" void fn_1_76D0C(Weights* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, fn_1_771C4());
    self->enabled = 1;
    s32 a = fn_1_75AC4(self);
    if (a < 0) {
        self->enabled = 0;
    }
    s32 b = fn_1_75BA4(self);
    if (b < 0) {
        self->enabled = 0;
    }
    for (s32 i = 19; i >= 0; i--) {
        s32 col = i * 2 + 2;
        f32 scale = fn_1_1798B0(r, b + 0x1F, col);
        self->base[i] = fn_1_1798B0(r, a + 0xB, col) * scale;
        for (s32 j = 7; j >= 0; j--) {
            self->byPlace[i][j] = fn_1_1798B0(r, j + 0x33, col);
        }
        for (s32 k = 19; k >= 0; k--) {
            self->byProgress[i][k] = fn_1_1798B0(r, k + 0x47, col);
        }
        self->behind[i] = fn_1_1798B0(r, 0x65, col);
        self->ahead[i] = fn_1_1798B0(r, 0x66, col);
        self->close[i] = fn_1_1798B0(r, 0x67, col);
    }
    self->nearDistSq = fn_1_1798B0(r, 0x62, 0);
    self->nearDistSq = self->nearDistSq * self->nearDistSq;
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2C)(obj, r);
    self->loaded = 1;
}

#pragma fp_contract off
extern "C" s32 fn_1_76EF0(Weights* self, Kart* kart) {
    f32 w[20];
    if (!self->enabled) {
        return 0;
    }
    f32 sum = lbl_1_rodata_14910;
    s32 place = MAX(MIN(fn_1_57474(kart) - 1, 7), 0);
    f32 progress = MAX(MIN(fn_1_5754C(kart), lbl_1_rodata_14914), lbl_1_rodata_14910);
    s32 bucket = (s32)(lbl_1_rodata_14918 * progress);
    Kart* other = kart->target;
    u8 isClose;
    if (other) {
        f32 dy = kart->y - other->y;
        f32 dx = kart->x - other->x;
        f32 dz = kart->z - other->z;
        isClose = dx * dx + dy * dy + dz * dz < self->nearDistSq;
    } else {
        isClose = 0;
    }
    for (s32 i = 19; i >= 0; i--) {
        w[i] = self->byProgress[i][bucket] * (self->base[i] * self->byPlace[i][place]);
        if (other) {
            s32 mine = fn_1_57474(kart);
            if (fn_1_57474(other) < mine) {
                w[i] *= self->behind[i];
            } else {
                w[i] *= self->ahead[i];
            }
            if (isClose) {
                w[i] *= self->close[i];
            }
        }
        sum += w[i];
    }
    f32 roll = self->rng->range(sum);
    s32 pick;
    if (roll < lbl_1_rodata_1491C) {
        pick = 3;
    } else {
        for (pick = 19; pick >= 0; pick--) {
            if (lbl_1_rodata_14910 < w[pick]) {
                roll -= w[pick];
                if (roll < lbl_1_rodata_1491C) {
                    break;
                }
            }
        }
    }
    return pick + 1;
}
#pragma fp_contract reset
