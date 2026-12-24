// main_rel unit .text 0x2B3E04..0x2B4224 (Havok, no public source: names are
// placeholders): constructor of an object holding a 0x24-byte parameter record
// (it also fills a static table of 13 normalised directions), its deleting
// destructor, and the static initialiser of the unit.
#include "fake_tgmath.h"

typedef float f32;
typedef signed short s16;
typedef signed int s32;

struct Dir {
    f32 x, y, z, w;
    f32 weight;
    s32 index;
    s32 pad[2];
};

struct Params {
    f32 a[3];
    f32 aw; // not copied by the constructor
    f32 b[4];
    s32 n;
};

struct Obj {
    void *vtable;    // 0x00
    void *owner;     // 0x04
    s32 unk8;        // 0x08
    void *unkC;      // 0x0C
    char pad[0x30];
    Params params;   // 0x40
};

extern "C" {
extern char lbl_1_data_38A98[];
extern char lbl_1_data_38AB4[];
extern f32 lbl_1_bss_671A0[];
extern Dir lbl_1_bss_671B0[];
extern f32 __float_epsilon[];
extern f32 __float_max[];
extern f32 __float_min[];
void fn_1_236F64(void *p, unsigned int size, int n);
void fn_80007024(void *ptr, void *ctor, void *dtor, int size, int count);
void fn_1_2B4224(void);
void fn_1_2B41B8(void);
}

static inline void set(Dir &d, f32 x, f32 y, f32 z, f32 w, f32 weight) {
    d.x = x;
    d.y = y;
    d.z = z;
    d.w = w;
    d.weight = weight;
}

#pragma force_active on
__declspec(section ".ctors") static void *const ctor_ref = (void *)fn_1_2B41B8;
#pragma force_active off

// The retail code stores f6 into every record's w without ever setting it
// (an uninitialised vector w). The five leading floats only place `w` in f6.
extern "C" void fn_1_2B3E04(Obj *o, const Params *src, void *unkC, void *owner, f32, f32, f32,
                            f32, f32, f32 w) {
    Dir *d = lbl_1_bss_671B0;
    s32 i;

    o->vtable = lbl_1_data_38A98;

    set(d[0], 1.0f, 0.0f, 0.0f, w, 0.0f);
    set(d[1], 0.0f, 1.0f, 0.0f, w, 0.0f);
    set(d[2], 0.0f, 0.0f, 1.0f, w, 0.0f);
    set(d[3], 0.0f, 1.0f, 1.0f, w, 0.2f);
    set(d[4], 1.0f, 0.0f, 1.0f, w, 0.2f);
    set(d[5], 1.0f, 1.0f, 0.0f, w, 0.2f);
    set(d[6], 0.0f, 1.0f, -1.0f, w, 0.25f);
    set(d[7], 1.0f, 0.0f, -1.0f, w, 0.25f);
    set(d[8], 1.0f, -1.0f, 0.0f, w, 0.25f);
    set(d[9], 1.0f, 1.0f, 1.0f, w, 0.3f);
    set(d[10], 1.0f, 1.0f, -1.0f, w, 0.32f);
    set(d[11], 1.0f, -1.0f, -1.0f, w, 0.32f);
    set(d[12], 1.0f, -1.0f, -1.0f, w, 0.34f);

    for (i = 0; i < 13; i++) {
        f32 len = sqrtf(d[i].x * d[i].x + d[i].y * d[i].y + d[i].z * d[i].z);
        if (len != 0.0f) {
            f32 s = 1.0f / len;
            d[i].x *= s;
            d[i].y *= s;
            d[i].z *= s;
        }
        d[i].index = i;
    }

    o->params.a[0] = src->a[0];
    o->params.a[1] = src->a[1];
    o->params.a[2] = src->a[2];
    o->params.b[0] = src->b[0];
    o->params.b[1] = src->b[1];
    o->params.b[2] = src->b[2];
    o->params.b[3] = src->b[3];
    o->params.n = src->n;
    o->unkC = unkC;
    o->owner = owner;
    o->unk8 = 0;
}

extern "C" Obj *fn_1_2B4168(Obj *o, s16 flags) {
    if (o != 0) {
        o->vtable = lbl_1_data_38AB4;
        if (flags > 0) {
            fn_1_236F64(o, (unsigned int)o->owner, 0x16);
        }
    }
    return o;
}

extern "C" void fn_1_2B41B8(void) {
    lbl_1_bss_671A0[0] = __float_epsilon[0];
    lbl_1_bss_671A0[1] = __float_max[0];
    lbl_1_bss_671A0[2] = __float_min[0];
    fn_80007024(lbl_1_bss_671B0, (void *)fn_1_2B4224, 0, sizeof(Dir), 13);
}
