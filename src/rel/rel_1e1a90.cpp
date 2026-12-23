// REL unit .text 0x1E1A90..0x1E1BF4: piecewise-linear curve evaluation.
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
extern const f32 lbl_1_rodata_1734C;
extern const f32 lbl_1_rodata_17348;
}

static inline void* dataOf(void* o) { return *(void**)((u8*)o + 0x10); }

// Object: +0x8 mode, +0xC point count, +0x10 xs container, +0x14 ys container,
// +0x18 range min, +0x1C range max.
extern "C" f32 fn_1_1E1A90(void* self, f32 x) {
    u8* s = (u8*)self;
    f32 a = *(f32*)(s + 0x18);
    f32 b = *(f32*)(s + 0x1C);
    f32 v;
    if (a <= x && x <= b) {
        v = x;
    } else if (*(s32*)(s + 8) == 0) {
        f32 t = (x - a) / (b - a);
        f32 frac;
        if (t < lbl_1_rodata_1734C) {
            frac = t - (f32)(s32)(t - lbl_1_rodata_17348);
        } else {
            frac = t - (f32)(s32)t;
        }
        v = frac * (b - a) + a;
    } else {
        v = (x < a) ? a : b;
    }

    s32 n = *(s32*)(s + 0xC);
    f32* xs = (f32*)dataOf(*(void**)(s + 0x10));
    f32* ys = (f32*)dataOf(*(void**)(s + 0x14));
    s32 i = 1;
    for (; i < n; i++) {
        if (v <= xs[i]) break;
    }
    f32 t = (v - xs[i - 1]) / (xs[i] - xs[i - 1]);
    return t * (ys[i] - ys[i - 1]) + ys[i - 1];
}
