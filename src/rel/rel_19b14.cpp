// REL unit .text 0x19B14..0x1A2F0 (Camera): camera update wrapper.
//
// Kart not ready (flag 0x4 clear, type 0xE with flag 0x8): look at the kart
// object from behind, easing distance (0x2E4) and height (0x2E8) by speed.
// Otherwise run fn_1_1A754; after a jump of the kart (speed above 50) run it
// once on a copy of the parameter block with all smoothing turned off.
// Names are local placeholders: only offsets, constants and calls are verified.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

// Component access through a cast keeps the temporaries in memory, as retail does.
struct Vec3 {
    f32 x, y, z;
    f32& operator[](int i) { return ((f32*)this)[i]; }
    const f32& operator[](int i) const { return ((const f32*)this)[i]; }
    Vec3() {}
    Vec3(f32 a, f32 b, f32 c) { (*this)[0] = a; (*this)[1] = b; (*this)[2] = c; }
    Vec3(const Vec3& o) { (*this)[0] = o[0]; (*this)[1] = o[1]; (*this)[2] = o[2]; }
    Vec3& operator=(const Vec3& o) {
        (*this)[0] = o[0];
        (*this)[1] = o[1];
        (*this)[2] = o[2];
        return *this;
    }
};

inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vec3 operator*(const Vec3& a, f32 s) { return Vec3(a.x * s, a.y * s, a.z * s); }

struct Mtx44 {
    f32 m[4][4];
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern char* lbl_1_bss_84C0;
extern void* lbl_1_bss_4AD4;
extern char lbl_1_bss_50A0[];
extern char lbl_1_data_2270[];
extern char lbl_1_data_24CC[];

char* fn_1_4ED10(void* list, s32 player);
char* fn_1_4EDC8(void* list, s32 player);
void* fn_1_13EA0(void* cameras);
void fn_1_59DE8(void* kart, Mtx44* out);
void fn_1_1A2F0(void* dst, const void* src);
void fn_1_1A754(void* self, void* outMat, void* arg);
void fn_800A66FC(Mtx44* m);
void fn_800A6EE0(Mtx44* m, const Vec3* t);
void fn_800A76F8(Mtx44* m, const void* quat);
void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);
}

/* function-local static at statics+off with its init guard behind it */
static inline f32 lazyStatic(s32 off, f32 value) {
    if (!AT(s8, lbl_1_bss_50A0, off + 4)) {
        AT(s8, lbl_1_bss_50A0, off + 4) = 1;
        AT(f32, lbl_1_bss_50A0, off) = value;
    }
    return AT(f32, lbl_1_bss_50A0, off);
}

static inline void approach(f32& v, f32 target, f32 rate, f32 dt) {
    if (v < target) {
        v = dt * rate + v;
        v = v < target ? v : target;
    } else if (v > target) {
        v = v - dt * rate;
        v = v > target ? v : target;
    }
}

// arg is only forwarded to fn_1_1A754.
extern "C" void fn_1_19B14(void* self, void* outMat, void* arg) {
    char* kart = fn_1_4ED10(lbl_1_bss_12C5C, AT(s32, self, 8));

    if (!kart || !(AT(u32, kart, 0x10) & 4)) {
        if (kart && (AT(u32, kart, 0x10) & 8) && AT(s32, kart, 0x14) == 0xE) {
            Mtx44 m;
            fn_800A66FC(&m);
            fn_800A6EE0(&m, &AT(Vec3, kart, 0x1C));
            fn_800A76F8(&m, kart + 0x28);

            f32 distBase = lazyStatic(0x4EC, 3.0f);
            f32 heightBase = lazyStatic(0x4F4, 0.75f);
            f32 distScale = lazyStatic(0x4FC, 0.75f);
            f32 heightScale = lazyStatic(0x504, 0.1f);
            f32 distRate = lazyStatic(0x50C, 2.0f);
            f32 heightRate = lazyStatic(0x514, 0.5f);

            f32 speed = AT(f32, fn_1_4EDC8(lbl_1_bss_12C5C, AT(s32, self, 8)), 0x8BC);
            f32 dt = 0.001f * AT(u32, AT(char*, lbl_1_bss_84C0, 4), 8);
            approach(AT(f32, self, 0x2E4), distScale * speed + distBase, distRate, dt);
            approach(AT(f32, self, 0x2E8), heightScale * speed + heightBase, heightRate, dt);

            Vec3 fwd(m.m[1][0], m.m[1][1], m.m[1][2]);
            Vec3 up(m.m[2][0], m.m[2][1], m.m[2][2]);
            Vec3 pos = AT(Vec3, kart, 0x1C);
            Vec3 lift = up * AT(f32, self, 0x2E8);
            Vec3 eye = fwd * -AT(f32, self, 0x2E4) + lift + pos;
            Vec3 target = pos + lift;
            fn_800A7B64(outMat, &eye, &target, &up);
        }
        return;
    }

    AT(f32, self, 0x2E4) = 3.0f;
    AT(f32, self, 0x2E8) = 0.75f;

    Vec3 last = AT(Vec3, self, 0x78);
    Mtx44 m;
    fn_800A66FC(&m);
    fn_1_59DE8(kart, &m);
    Vec3 diff = Vec3(m.m[3][0], m.m[3][1], m.m[3][2]) - last;

    f32 maxSpeed = lazyStatic(0x51C, 50.0f);
    f32 dt = 0.001f * AT(u32, AT(char*, lbl_1_bss_84C0, 4), 8);
    diff.z = 0.0f;
    if (dt == 0.0f) {
        dt = 1.0f / lazyStatic(0x524, 10.0f);
    }
    f32 xx = diff.x * diff.x;
    f32 yy = diff.y * diff.y;
    f32 zz = diff.z * diff.z;
    if (sqrtf(zz + (xx + yy)) / dt > maxSpeed) {
        AT(u8, self, 0x14) = 1;
    }

    if (!AT(u8, self, 0x14)) {
        fn_1_1A754(self, outMat, arg);
        return;
    }

    AT(u8, self, 0x14) = 0;
    Mtx44 m2;
    fn_800A66FC(&m2);
    fn_1_59DE8(kart, &m2);
    AT(Vec3, self, 0x128) = Vec3(m2.m[1][0], m2.m[1][1], m2.m[1][2]);
    AT(s32, self, 0x120) = 0;
    AT(u8, self, 0x124) = 0;
    AT(u8, self, 0x168) = 0;
    AT(f32, self, 0x16C) = 999.0f;
    AT(f32, self, 0x2BC) = 999.0f;
    AT(f32, self, 0x144) = AT(f32, AT(char*, fn_1_13EA0(lbl_1_bss_4AD4), 0x140), 8);

    s32 params[0x218 / 4]; // copy of the parameter block
    fn_1_1A2F0(params, AT(void*, self, 0xC));
    AT(f32, params, 0x3C) = 1.0f;
    AT(f32, params, 0x4C) = 1.0f;
    AT(f32, params, 0x50) = 1.0f;
    AT(f32, params, 0x54) = 1.0f;
    AT(f32, params, 0x74) = 1.0f;
    AT(u8, params, 0xAC) = 0;
    AT(f32, params, 0xB0) = 1.0f;
    AT(f32, params, 0xB4) = 100.0f;
    AT(f32, params, 0xB8) = 101.0f;
    AT(f32, params, 0xC4) = 0.0f;
    AT(f32, params, 0xC8) = 0.0f;
    AT(f32, params, 0xCC) = 0.0f;
    AT(f32, params, 0xD0) = 0.0f;
    AT(f32, params, 0xD4) = 0.0f;
    AT(f32, params, 0xD8) = 0.0f;
    AT(u8, params, 0x5C) = 0;
    AT(u8, params, 0xE0) = 0;
    AT(f32, params, 0xE4) = 0.0f;
    AT(f32, params, 0x100) = 1.0f;

    void* saved = AT(void*, self, 0xC);
    AT(void*, self, 0xC) = params;
    fn_1_1A754(self, outMat, arg);
    if (AT(void*, self, 0xC) == params) {
        AT(void*, self, 0xC) = saved;
    }
    // inlined destructor of the copy
    AT(void*, params, 4) = lbl_1_data_24CC;
    AT(void*, params, 4) = lbl_1_data_2270;
}
