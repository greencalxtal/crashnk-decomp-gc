// REL unit .text 0x9D7B4..0x9DE4C (Kart physics).
// fn_1_9D7B4: fn_1_9C7AC with the guard at VP(+0x38)+0xF0, constant 0.015f and
// tuning entries 0x178/0x17C.
// fn_1_9D92C: per-frame update, same shape as fn_1_9D110; calls fn_1_9D7B4.
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

extern "C" {
extern f32* lbl_1_bss_3ECE4;   // tuning table (f32 words, indexed by byte offset)
extern f32 lbl_1_bss_68C50[4]; // zero vector
extern f32 lbl_1_bss_219B4;    // function-local static, lazily set to 0.005f
extern s8 lbl_1_bss_219B8;     // its init guard

void fn_1_8B78C(void* obj, void* vec);
f32 fn_1_9B798(void* self, void* a, void* b, void* c, f32 k);
double fn_80082188(double);   // acos wrapper
}

#define FP(p, off) (*(f32*)((u8*)(p) + (off)))
#define VP(p, off) (*(void**)((u8*)(p) + (off)))
#define TUNE(off) FP(lbl_1_bss_3ECE4, off)

struct KartVt {
    void* v00; void* v04;
    void* v08; void* v0C; void* v10; void* v14; void* v18; void* v1C;
    void* v20; void* v24; void* v28; void* v2C; void* v30; void* v34;
    void (*v38)(void* self, f32 a, f32 b);                     // 0x38
    void (*v3C)(void* self, void* vec);                        // 0x3C
    void (*v40)(void* self, void* tune, f32 k);                // 0x40
    void (*v44)(void* self, void* tune, f32 k);                // 0x44
    void (*v48)(void* self, void* tune, f32 a, f32 b);         // 0x48
};

#define VT(self) (*(KartVt**)(self))

extern "C" void fn_1_9D7B4(void* self) {
    f32 tmp[4];
    if (*(u32*)((u8*)VP(self, 0x38) + 0xF0) == 0) {
        return;
    }
    void* obj = *(void**)VP(self, 0x2C);
    f32 s = fn_1_9B798(self, (u8*)obj + 0x10, (u8*)obj + 0x30, (u8*)self + 0x70, 0.015f);
    if (*(u8*)((u8*)VP(self, 0x38) + 0x44) != 0) {
        s = s * TUNE(0x17C);
    } else {
        s = s * TUNE(0x178);
    }
    void* o = *(void**)VP(self, 0x2C);
    f32 vx = FP(o, 0x70), vy = FP(o, 0x74), vz = FP(o, 0x78);
    f32 nx = FP(obj, 0x20), ny = FP(obj, 0x24), nz = FP(obj, 0x28);
    f32 d = vx * nx + vy * ny + vz * nz;
    tmp[0] = (vx - nx * d) + nx * s;
    tmp[1] = (vy - ny * d) + ny * s;
    tmp[2] = (vz - nz * d) + nz * s;
    tmp[3] = FP(o, 0x7C);
    fn_1_8B78C(o, tmp);
}

extern "C" void fn_1_9D92C(void* self) {
    f32 zero[4];
    zero[0] = lbl_1_bss_68C50[0];
    zero[1] = lbl_1_bss_68C50[1];
    zero[2] = lbl_1_bss_68C50[2];
    zero[3] = lbl_1_bss_68C50[3];
    fn_1_8B78C(*(void**)VP(self, 0x2C), zero);
    VT(self)->v40(self, lbl_1_bss_3ECE4, 2.0f * TUNE(0x184));

    if (*(u8*)((u8*)self + 0xA0) != 0) {
        FP(self, 0x50) = FP(self, 0x90);
        FP(self, 0x54) = FP(self, 0x94);
        FP(self, 0x58) = FP(self, 0x98);
        FP(self, 0x5C) = FP(self, 0x9C);
    }

    void* o = *(void**)VP(self, 0x2C);
    f32 ux = FP(o, 0x20), uy = FP(o, 0x24), uz = FP(o, 0x28);
    f32 d = FP(self, 0x70) * ux + FP(self, 0x74) * uy + FP(self, 0x78) * uz;
    FP(self, 0x70) = FP(self, 0x70) - ux * d;
    FP(self, 0x74) = FP(self, 0x74) - uy * d;
    FP(self, 0x78) = FP(self, 0x78) - uz * d;

    f32 x = FP(self, 0x70), y = FP(self, 0x74), z = FP(self, 0x78);
    f32 len2 = x * x + y * y + z * z;
    if (len2 >= 0.001f) {
        f32 len = sqrtf(len2);
        f32 inv = 1.0f / len;
        FP(self, 0x70) = FP(self, 0x70) * inv;
        FP(self, 0x74) = FP(self, 0x74) * inv;
        FP(self, 0x78) = FP(self, 0x78) * inv;
    } else {
        void* r3 = *(void**)VP(self, 0x2C);
        FP(self, 0x70) = FP(r3, 0x10);
        FP(self, 0x74) = FP(r3, 0x14);
        FP(self, 0x78) = FP(r3, 0x18);
        FP(self, 0x7C) = FP(r3, 0x1C);
    }

    if (lbl_1_bss_219B8 == 0) {
        lbl_1_bss_219B8 = 1;
        lbl_1_bss_219B4 = 0.005f;
    }
    f32 rate;
    if (*(u8*)((u8*)self + 0x48) != 0) {
        rate = lbl_1_bss_219B4;
    } else {
        rate = 0.1f;
    }
    if (rate != 0.0f) {
        VT(self)->v3C(self, (u8*)self + 0x50);
    }

    if (*(u8*)((u8*)self + 0x48) != 0) {
        f32 a = (FP(self, 0x44) < 5.0f) ? TUNE(0x16C) : TUNE(0x168);
        VT(self)->v38(self, 0.0f, a);
    } else {
        f32 a = (FP(self, 0x44) < 5.0f) ? TUNE(0x164) : TUNE(0x160);
        VT(self)->v38(self, a, 0.0f);
    }
    VT(self)->v44(self, lbl_1_bss_3ECE4, TUNE(0x1AC));

    void* p = *(void**)VP(self, 0x2C);
    f32 dot = FP(p, 0x14) * FP(p, 0x54) + FP(p, 0x10) * FP(p, 0x50) + FP(p, 0x18) * FP(p, 0x58);
    if ((f32)fn_80082188(dot) > 1.0f) {
        VT(self)->v48(self, lbl_1_bss_3ECE4, TUNE(0x1B8), TUNE(0x1BC));
    } else {
        VT(self)->v48(self, lbl_1_bss_3ECE4, TUNE(0x1B0), TUNE(0x1B4));
    }

    fn_1_9D7B4(self);

    void* k = *(void**)VP(self, 0x2C);
    f32 dt = FP(self, 0x3C);
    f32 lim;
    if (*(u8*)((u8*)VP(self, 0x38) + 0x44) != 0) {
        lim = dt * TUNE(0x174);
    } else {
        lim = dt * TUNE(0x170);
    }
    f32 room = FP(self, 0x60) - FP(self, 0x80);
    if (lim >= room) {
        lim = room;
    }
    if (lim > 0.0f) {
        void* tgt = VP(k, 0x94);
        f32 m = (lim / dt) * FP(tgt, 0x1B0);
        FP(tgt, 0x80) = FP(tgt, 0x80) + FP(k, 0x10) * m;
        FP(tgt, 0x84) = FP(tgt, 0x84) + FP(k, 0x14) * m;
        FP(tgt, 0x88) = FP(tgt, 0x88) + FP(k, 0x18) * m;
    }
}
