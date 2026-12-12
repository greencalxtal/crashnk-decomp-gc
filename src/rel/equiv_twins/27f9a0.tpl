//@ group: fn_1_27F9A0
//@ reference: fn_1_27F9A0
// 1252 B, 2 copies. Filter over a 0x60-byte element array (count +4, data +8):
// for each element from the end, transform the element's +0x20 vector through
// fn_1_2F1DAC twice (source matrices at a->0+0x150 and b+0x190) and take the
// plane distance t.x*b->1E0 + t.y*b->1E4 + t.z*b->1E8 - b->1F0; an element at or
// behind the threshold is removed (last element copied over it, count--), a
// nearer one writes the projected point into the wrapper's +0x20/+0x44 and is
// rejected (all remaining skipped) when it is farther than the scaled
// threshold from the element position at +0x20; accepted elements are pushed
// into the other array (0x80 stride) and, if none was rejected, the saved
// 0x60-byte sub-object is pushed into the first array. The wrapper vtable is
// set to the base then the derived class and reset in reverse at the end.
#include "rel/twins.h"

// The d-element's sub-object is copied as 0x64 bytes (through +0x60); the
// c-element is a 0x60-byte type without the last word. Both hold a byte at
// +0x40 (retail: lbz/stb, never a word copy) and floats elsewhere in the
// 0x44..0x54 block.
struct Eq27F9A0Sub {
    float f0;       // 0x00
    float f4;       // 0x04
    float f8;       // 0x08
    float fC;       // 0x0C
    float f10;      // 0x10
    float f14;      // 0x14
    float f18;      // 0x18
    float f1C;      // 0x1C
    float f20;      // 0x20
    float f24;      // 0x24
    float f28;      // 0x28
    float f2C;      // 0x2C
    float f30;      // 0x30
    float f34;      // 0x34
    float f38;      // 0x38
    float f3C;      // 0x3C
    u8 f40;         // 0x40
    u8 pad41[3];
    float f44;      // 0x44
    float f48;      // 0x48
    float f4C;      // 0x4C
    float f50;      // 0x50
    float f54;      // 0x54
    u32 f58;        // 0x58
    u32 f5C;        // 0x5C
    u32 f60;        // 0x60
};

struct Eq27F9A0CElem {
    float f0;       // 0x00
    float f4;       // 0x04
    float f8;       // 0x08
    float fC;       // 0x0C
    float f10;      // 0x10
    float f14;      // 0x14
    float f18;      // 0x18
    float f1C;      // 0x1C
    float f20;      // 0x20
    float f24;      // 0x24
    float f28;      // 0x28
    float f2C;      // 0x2C
    float f30;      // 0x30
    float f34;      // 0x34
    float f38;      // 0x38
    float f3C;      // 0x3C
    u8 f40;         // 0x40
    u8 pad41[3];
    float f44;      // 0x44
    float f48;      // 0x48
    float f4C;      // 0x4C
    float f50;      // 0x50
    float f54;      // 0x54
    u32 f58;        // 0x58
    u32 f5C;        // 0x5C
};

struct Eq27F9A0Elem {
    void* vt;              // 0x00
    u32 f4;                // 0x04
    u32 f8;                // 0x08
    u32 fC;                // 0x0C
    Eq27F9A0Sub sub;       // 0x10
};

struct Eq27F9A0List {
    u8 pad0[4];
    u32 count;             // 0x04
    u8* array;             // 0x08
};

struct Eq27F9A0A {
    void* f0;              // 0x00
};

struct Eq27F9A0B {
    u8 pad0[0x150];
    u8 f150[0x40];         // 0x150
    u8 f190[0x50];         // 0x190
    float f1E0;            // 0x1E0
    float f1E4;            // 0x1E4
    float f1E8;            // 0x1E8
    float f1EC;            // 0x1EC
    float f1F0;            // 0x1F0
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern float ${s3};
extern void ${s4}(void* obj);
extern void ${s5}(float* out, void* matrix, void* vec);
extern float ${s6};
extern void ${s7}(Eq27F9A0List* list, void* pos, u32 n, Eq27F9A0Elem* value);
extern void ${s8}(Eq27F9A0List* list, void* pos, u32 n, Eq27F9A0CElem* value);
}

static void copy_sub(Eq27F9A0Sub* d, const Eq27F9A0Sub* s) {
    d->f0 = s->f0;   d->f4 = s->f4;   d->f8 = s->f8;   d->fC = s->fC;
    d->f10 = s->f10; d->f14 = s->f14; d->f18 = s->f18; d->f1C = s->f1C;
    d->f20 = s->f20; d->f24 = s->f24; d->f28 = s->f28; d->f2C = s->f2C;
    d->f30 = s->f30; d->f34 = s->f34; d->f38 = s->f38; d->f3C = s->f3C;
    d->f40 = s->f40;
    d->f44 = s->f44; d->f48 = s->f48; d->f4C = s->f4C;
    d->f50 = s->f50; d->f54 = s->f54;
    d->f58 = s->f58; d->f5C = s->f5C; d->f60 = s->f60;
}

static void copy_celem(Eq27F9A0CElem* d, const Eq27F9A0CElem* s) {
    d->f0 = s->f0;   d->f4 = s->f4;   d->f8 = s->f8;   d->fC = s->fC;
    d->f10 = s->f10; d->f14 = s->f14; d->f18 = s->f18; d->f1C = s->f1C;
    d->f20 = s->f20; d->f24 = s->f24; d->f28 = s->f28; d->f2C = s->f2C;
    d->f30 = s->f30; d->f34 = s->f34; d->f38 = s->f38; d->f3C = s->f3C;
    d->f40 = s->f40;
    d->f44 = s->f44; d->f48 = s->f48; d->f4C = s->f4C;
    d->f50 = s->f50; d->f54 = s->f54;
    d->f58 = s->f58; d->f5C = s->f5C;
}

extern "C" void ${name}(Eq27F9A0A* a, Eq27F9A0B* b, Eq27F9A0List* c,
                       Eq27F9A0List* d, float threshold) {
    u32 idx = d->count;
    Eq27F9A0Elem* src = (Eq27F9A0Elem*)(d->array + (idx - 1) * 0x80);
    Eq27F9A0Elem w;
    w.vt = &${s1};
    w.f4 = src->f4;
    w.vt = &${s2};
    w.f8 = src->f8;
    w.fC = src->fC;
    copy_sub(&w.sub, &src->sub);
    Eq27F9A0CElem sub;
    copy_celem(&sub, (Eq27F9A0CElem*)&src->sub);
    float thresh = threshold;
    float limit = ${s3} * (thresh * thresh);
    float sx = src->sub.f10;
    float sy = src->sub.f14;
    float sz = src->sub.f18;
    int ok = 1;
    for (u32 i = c->count; i != 0; i--) {
        Eq27F9A0CElem* e = (Eq27F9A0CElem*)(c->array + (i - 1) * 0x60);
        ${s4}(a->f0);
        float v[4];
        ${s5}(v, (u8*)a->f0 + 0x150, (u8*)e + 0x20);
        float bv[4];
        bv[0] = v[0];
        bv[1] = v[1];
        bv[2] = v[2];
        bv[3] = v[3];
        ${s4}(b);
        float t[4];
        ${s5}(t, (u8*)b + 0x190, bv);
        float dist = t[0] * b->f1E0 + t[1] * b->f1E4 + t[2] * b->f1E8 - b->f1F0;
        if (dist >= thresh) {
            u32 cnt = c->count;
            Eq27F9A0CElem* last = (Eq27F9A0CElem*)(c->array + (cnt - 1) * 0x60);
            copy_celem(e, last);
            c->count = cnt - 1;
            continue;
        }
        float k = ${s6} * dist;
        float nx = v[0] - k * e->f0;
        float ny = v[1] - k * e->f4;
        float nz = v[2] - k * e->f8;
        w.sub.f20 = nx;
        w.sub.f24 = ny;
        w.sub.f28 = nz;
        w.sub.f44 = dist;
        float dx = nx - sx;
        float dy = ny - sy;
        float dz = nz - sz;
        if (dx * dx + dy * dy + dz * dz < limit) {
            ok = 0;
            break;
        }
        ${s7}(d, d->array + d->count * 0x80, 1, &w);
    }
    if (ok) ${s8}(c, c->array + c->count * 0x60, 1, &sub);
    w.vt = &${s2};
    w.vt = &${s1};
}
