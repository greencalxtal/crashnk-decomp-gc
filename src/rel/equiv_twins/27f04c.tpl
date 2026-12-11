//@ group: fn_1_27F04C
//@ reference: fn_1_27F04C
// 652 B, 2 copies. Plane projection: takes a 4-vector from a+0x150, negates it,
// asks the self object to build a result from it, transforms it through
// p = *self and again through a+0x190, then computes the plane distance
// d = v2.x*a[0x1E0] + v2.y*a[0x1E4] + v2.z*a[0x1E8] - a[0x1F0]. If d is below
// the rodata threshold the function returns the rodata default; otherwise it
// stores d at out+0x44, the source vector at out+0, the scaled and projected
// points at out+0x10, the result row at out+0x20, the flag byte at out+0x40
// and the second projection at out+0x30, and returns d.
#include "rel/twins.h"

struct Eq27F04CVec {
    float x, y, z, w;
};

struct Eq27F04CA {
    u8 pad0[0x150];
    u8 f150[0x40];      // 0x150
    u8 f190[0x50];      // 0x190
    float f1E0;         // 0x1E0
    float f1E4;         // 0x1E4
    float f1E8;         // 0x1E8
    float f1EC;         // 0x1EC
    float f1F0;         // 0x1F0
};

struct Eq27F04CRes {
    float f0, f4, f8, fC;
};

struct Eq27F04COut {
    float f0, f4, f8, fC;
    float f10, f14, f18, f1C;
    float f20, f24, f28, f2C;
    float f30, f34, f38, f3C;
    u8 f40;
    u8 pad41[3];
    float f44;
};

extern "C" {
extern void ${s1}(void* p);
extern void ${s2}(float* out, void* a, void* b);
extern void* ${s3}(void* self, float* n, int zero);
extern void ${s4}(float* out, void* a, void* b);
extern float ${s5};
extern float ${s6};
extern float ${s7};
}

extern "C" float ${name}(void* self, Eq27F04CA* a, Eq27F04COut* out) {
    Eq27F04CVec v;
    ${s1}(a);
    ${s2}(&v.x, a->f150, &a->f1E0);
    float n[3];
    n[0] = -v.x;
    n[1] = -v.y;
    n[2] = -v.z;
    Eq27F04CRes* r = (Eq27F04CRes*)${s3}(self, n, 0);
    Eq27F04CA* p = *(Eq27F04CA**)self;
    ${s1}(p);
    Eq27F04CVec q;
    ${s4}(&q.x, p->f150, r);
    float qx = q.x, qy = q.y, qz = q.z;
    ${s1}(a);
    Eq27F04CVec v2;
    ${s4}(&v2.x, a->f190, &qx);
    float d = v2.x * a->f1E0 + v2.y * a->f1E4 + v2.z * a->f1E8 - a->f1F0;
    if (d >= ${s5}) {
        out->f44 = d;
        float scale = ${s7};
        out->f0 = v.x;
        out->f4 = v.y;
        out->f8 = v.z;
        out->fC = v.w;
        float t6 = d * v.x;
        float t7 = d * v.y;
        float t8 = d * v.z;
        out->f10 = qx - scale * t6;
        out->f14 = qy - scale * t7;
        out->f18 = qz - scale * t8;
        out->f1C = v.w;
        out->f40 = 1;
        out->f20 = r->f0;
        out->f24 = r->f4;
        out->f28 = r->f8;
        out->f2C = r->fC;
        float tmp[3];
        tmp[0] = qx - t6;
        tmp[1] = qy - t7;
        tmp[2] = qz - t8;
        ${s1}(a);
        Eq27F04CVec v3;
        ${s4}(&v3.x, a->f190, tmp);
        out->f30 = v3.x;
        out->f34 = v3.y;
        out->f38 = v3.z;
        out->f3C = v3.w;
        return d;
    }
    return ${s6};
}
