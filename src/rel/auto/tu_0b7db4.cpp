// REL unit .text 0xB7DB4..0xB8DA0: AI driver following the track path.
#include "global.h"
#include "fake_tgmath.h"

struct Vec4 {
    f32 x, y, z, w;
};
struct Vec3 {
    f32 x, y, z;
};
struct PlaneObj {
    void* vtbl;
    u8 _04[0x18];
};

extern char* lbl_1_bss_730;
extern char* lbl_1_bss_27C0;
extern char* lbl_1_bss_1E0A4;
extern char* lbl_1_bss_60E68;
extern char* lbl_1_bss_B130;
extern char lbl_1_data_CDCC;
extern char lbl_1_data_CE1C;
extern f32 lbl_1_rodata_151AC;
extern f32 lbl_1_rodata_151B0;
extern f32 lbl_1_rodata_151B4;
extern f32 lbl_1_rodata_151B8;
extern f32 lbl_1_rodata_151BC;
extern f32 lbl_1_rodata_151C0;
extern f32 lbl_1_rodata_151C4;
extern f32 lbl_1_rodata_151D8;
extern f32 lbl_1_rodata_151DC;
extern f32 lbl_1_rodata_151E0;
extern f32 lbl_1_rodata_151E4;

extern "C" void __ct__8igObjectFv(void* self);
extern "C" s32 fn_1_757EC(void* path, s32 node);
extern "C" void fn_1_755AC(void* path, Vec3* out, s32 node, f32 t);
extern "C" s32 fn_1_75748(void* path, Vec3* pt, f32 t);
extern "C" void fn_1_7580C(void* path, s32 i, Vec3* out);
extern "C" u8 fn_1_232BAC(void* world, Vec4* p0, Vec4* p1, s32 a, s32 b);
extern "C" char* fn_1_23544C(void* obj, s32 i);
extern "C" u8 fn_1_13AF40(s32 list, void** out_obj, void* pos);
extern "C" void fn_800A9D7C(PlaneObj* plane, Vec3* point, Vec3* dir);
extern "C" void fn_800A9EA4(PlaneObj* plane, Vec3* p, Vec3* out);

#define F(o) (*(f32*)(self + (o)))
#define S(o) (*(s32*)(self + (o)))
#define B(o) (*(u8*)(self + (o)))
#define V(o) (*(Vec3*)(self + (o)))
#define PATH (*(void**)(lbl_1_bss_1E0A4 + 0x20))
// position of the kart body (four floats at +0x30)
#define BODY(obj) ((f32*)(*(char**)(**(char***)((obj) + 0x2C) + 0x94) + 0x30))

static inline s32 isJumpNode(s32 n) {
    return (n >= 0x4C && n <= 0x4E) || (n >= 0x54 && n <= 0x5A) || (n >= 0xAA && n <= 0xB3);
}

static inline void holdOnJump(char* self, f32* t) {
    if (*(s32*)(lbl_1_bss_27C0 + 0x50) == 0xD && isJumpNode(S(0xB0))) {
        *t = lbl_1_rodata_151C0;
        F(0xD4) = lbl_1_rodata_151C0;
    }
}

static inline void snapOffset(char* self, f32 t) {
    if (t <= lbl_1_rodata_151BC) {
        F(0xD4) = lbl_1_rodata_151B8;
    } else if (t >= lbl_1_rodata_151AC) {
        F(0xD4) = lbl_1_rodata_151B0;
    } else {
        F(0xD4) = lbl_1_rodata_151C0;
    }
}

static inline void updateSpacing(char* self) {
    f32 dx = F(0xC4) - F(0xB4);
    f32 dy = F(0xC8) - F(0xB8);
    f32 dz = F(0xCC) - F(0xBC);
    F(0xD0) = dx * dx + dy * dy + dz * dz;
}

extern "C" void fn_1_B7DB4(char* self) {
    S(0xB0) = S(0xC0);
    V(0xB4) = V(0xC4);
    char* rng = lbl_1_bss_730 + 0x98;
    f32 r = (*(f32 (**)(void*, f32))(*(char**)rng + 0x20))(rng, lbl_1_rodata_151B0);
    f32 t = F(0xD4);
    u8 flip = 0;
    if (B(0xD8) != 0 && r < F(0xDC)) {
        if (B(0xE4) != 0) {
            t += F(0xE0);
            if (t > lbl_1_rodata_151B0) {
                flip = 1;
                t = lbl_1_rodata_151B4 - t;
            }
        } else {
            t -= F(0xE0);
            if (t < lbl_1_rodata_151B8) {
                flip = 1;
                t = -t - lbl_1_rodata_151B4;
            }
        }
    }
    if (B(0xE5) != 0) {
        snapOffset(self, t);
        t = F(0xD4);
    }
    holdOnJump(self, &t);
    S(0xC0) = fn_1_757EC(PATH, S(0xB0));
    if (F(0xD4) != t) {
        Vec3 from;
        Vec3 to;
        fn_1_755AC(PATH, &from, S(0xC0), F(0xD4));
        fn_1_755AC(PATH, &to, S(0xC0), t);
        Vec4 p0;
        Vec4 p1;
        p1.x = to.x;
        p1.y = to.y;
        p1.z = to.z;
        p1.w = lbl_1_rodata_151B0;
        p0.x = from.x;
        p0.y = from.y;
        p0.z = from.z;
        p0.w = lbl_1_rodata_151B0;
        if (!fn_1_232BAC(*(void**)(lbl_1_bss_60E68 + 0x74), &p0, &p1, 0, 0)) {
            F(0xD4) = t;
            if (flip) {
                B(0xE4) = !B(0xE4);
            }
        }
    }
    fn_1_755AC(PATH, &V(0xC4), S(0xC0), F(0xD4));
    updateSpacing(self);
}

extern "C" s32 fn_1_B810C(char* self) {
    Vec3 v = V(0xB4);
    f32* pos = (f32*)(*(char**)(fn_1_23544C(*(void**)(self + 0x70), 0) + 0x94) + 0x30);
    v.x -= pos[0];
    v.y -= pos[1];
    v.z -= pos[2];
    if (v.x * v.x + v.y * v.y + v.z * v.z < lbl_1_rodata_151C4) {
        return 1;
    }
    Vec3 w = V(0xC4);
    pos = (f32*)(*(char**)(fn_1_23544C(*(void**)(self + 0x70), 0) + 0x94) + 0x30);
    w.x -= pos[0];
    w.y -= pos[1];
    w.z -= pos[2];
    return w.x * w.x + w.y * w.y + w.z * w.z < F(0xD0);
}

static inline f32 length3(const Vec3& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline void scale3(Vec3& v, f32 k) {
    v.x *= k;
    v.y *= k;
    v.z *= k;
}

extern "C" void fn_1_B827C(char* self) {
    PlaneObj plane;
    __ct__8igObjectFv(&plane);
    plane.vtbl = &lbl_1_data_CE1C;
    plane.vtbl = &lbl_1_data_CDCC;

    Vec3 node;
    fn_1_7580C(PATH, S(0xB0), &node);
    Vec3 dir = node;
    f32* body = BODY(*(char**)(self + 0x70));
    Vec3 point;
    point.x = body[0];
    point.y = body[1];
    point.z = body[2];
    fn_800A9D7C(&plane, &point, &dir);
    Vec3 target = V(0xB4);
    Vec3 unused;
    fn_800A9EA4(&plane, &target, &unused);

    body = BODY(*(char**)(self + 0x70));
    Vec3 ahead;
    ahead.x = F(0xB4) - body[0];
    ahead.y = F(0xB8) - body[1];
    ahead.z = F(0xBC) - body[2];

    if (S(0x3C) == 5) {
        Vec3 d;
        d.x = F(0xC4) - body[0];
        d.y = F(0xC8) - body[1];
        d.z = F(0xCC) - body[2];
        scale3(d, lbl_1_rodata_151B0 / length3(d));
        Vec3 n;
        fn_1_7580C(PATH, S(0xB0), &n);
        scale3(n, lbl_1_rodata_151B0 / length3(n));
        scale3(n, lbl_1_rodata_151B8);
        char* obj = *(char**)(self + 0x70);
        if (d.x * n.x + d.y * n.y + d.z * n.z < lbl_1_rodata_151BC) {
            *(f32*)(obj + 0x90) = n.x;
            *(f32*)(obj + 0x94) = n.y;
            *(f32*)(obj + 0x98) = n.z;
            *(f32*)(obj + 0x9C) = lbl_1_rodata_151B0;
            *(u8*)(*(char**)(self + 0x70) + 0xA0) = 1;
        } else {
            *(u8*)(obj + 0xA0) = 0;
        }
    }

    scale3(ahead, lbl_1_rodata_151B0 / length3(ahead));
    V(0x80) = ahead;
    F(0x8C) = lbl_1_rodata_151B0;
}

extern "C" s32 fn_1_B8784(char* self) {
    Vec4 d = *(Vec4*)(self + 0xA0);
    f32* body = BODY(*(char**)(self + 0x70));
    Vec3 pos;
    pos.x = body[0];
    pos.y = body[1];
    pos.z = body[2];
    d.x -= pos.x;
    d.y -= pos.y;
    d.z -= pos.z;
    f32 len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len2 < lbl_1_rodata_151D8) {
        f32 len = sqrtf(len2);
        if (lbl_1_rodata_151C0 != len) {
            f32 inv = lbl_1_rodata_151B0 / len;
            d.x *= inv;
            d.y *= inv;
            d.z *= inv;
        } else {
            len = lbl_1_rodata_151C0;
        }
        if (len > lbl_1_rodata_151DC) {
            *(Vec4*)(self + 0x80) = d;
        }
        return 1;
    }
    if (S(0xB0) == -1) {
        Vec3 pt = pos;
        S(0xB0) = fn_1_75748(PATH, &pt, lbl_1_rodata_151C0);
        body = BODY(*(char**)(self + 0x70));
        Vec3 base;
        base.x = body[0];
        base.y = body[1];
        base.z = body[2];
        f32 best = lbl_1_rodata_151E0;
        for (f32 t = lbl_1_rodata_151B8; t <= lbl_1_rodata_151B0; t += lbl_1_rodata_151E4) {
            fn_1_755AC(PATH, &V(0xB4), S(0xB0), t);
            F(0xB4) -= base.x;
            F(0xB8) -= base.y;
            F(0xBC) -= base.z;
            f32 d2 = F(0xB4) * F(0xB4) + F(0xB8) * F(0xB8) + F(0xBC) * F(0xBC);
            if (d2 < best) {
                best = d2;
                F(0xD4) = t;
            }
        }
        f32 unused;
        holdOnJump(self, &unused);
        fn_1_755AC(PATH, &V(0xB4), S(0xB0), F(0xD4));
        S(0xC0) = fn_1_757EC(PATH, S(0xB0));
        fn_1_755AC(PATH, &V(0xC4), S(0xC0), F(0xD4));
        updateSpacing(self);
    }

    void* hit = 0;
    Vec3 here = V(0x10);
    if (fn_1_13AF40(*(s32*)(lbl_1_bss_B130 + 0x18), &hit, &here)) {
        if (B(0xE5) == 0) {
            snapOffset(self, F(0xD4));
            B(0xE5) = 1;
            fn_1_755AC(PATH, &V(0xC4), S(0xC0), F(0xD4));
            fn_1_755AC(PATH, &V(0xB4), S(0xB0), F(0xD4));
        }
    } else {
        B(0xE5) = 0;
    }
    while (fn_1_B810C(self)) {
        fn_1_B7DB4(self);
    }
    fn_1_B827C(self);
    return 1;
}
