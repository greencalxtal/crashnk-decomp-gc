// main_rel unit .text 0xDA288-0xDB0B8 (weapons, items, power-ups): the two
// kart-fired spawners, a script handler and two box-shaped trigger builders.
// Helpers are the ones of the neighbouring spawner unit (tu_0d81c8).
// Retail never writes some w components that the callees can see; they are
// zero here.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define PTRAT(p, off) (*(void**)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*(u8*)((u8*)(p) + (off)))

struct Vec4 {
    f32 v[4];
};

struct Quat {
    f32 s;
    f32 pad[3];
    f32 v[4];
};

// Random source embedded at +0x98 of the object in lbl_1_bss_730.
struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual s32 range(s32 n);    // 0x14
    virtual void v18();
    virtual void v1C();
    virtual f32 frand(f32 max);  // 0x20
};

extern "C" {

double sin(double x);

extern void* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_3ECF0;
extern void* lbl_1_bss_4A1B8;
extern f32 lbl_1_rodata_15718;
extern f32 lbl_1_rodata_1571C;
extern f32 lbl_1_rodata_15728;
extern f32 lbl_1_rodata_15744;
extern f32 lbl_1_rodata_15758;
extern f32 lbl_1_rodata_1575C;

void* fn_1_136A10(void* heap, s32 flag);
void* fn_1_196CF0(void* scene, void* type, s32 index);
u8 fn_8005A5AC(void* object, void* type);
void fn_1_2D6E8(void* mgr, void* obj);
void fn_1_2F15F8(f32 (*m)[4], const Quat* q);
void fn_1_17D24(f32* q, f32* v);
void fn_1_17E3C(f32* out, Quat* q, f32* v);
void fn_1_DB8D8(void* self, f32* out, Quat* rot, f32* vel, f32 s);
void* fn_1_D8734(void* self, u8* elem);
void* fn_1_CA438(void* heap, void* ent, Vec4* quad, Quat* rots);
void* fn_1_C42D4(void* heap, void* ent, Vec4* quad, Quat* rots, s32 handle);
void* fn_1_13A638(void* heap, f32* a, f32* b, f32* c, f32* d, void* self);
s32 fn_1_13B048(void* list, void* item);

}  // extern "C"

static inline void* pool() { return fn_1_136A10(PTRAT(lbl_1_bss_730, 0x54), 1); }

static inline Rng* rng() { return (Rng*)((u8*)lbl_1_bss_730 + 0x98); }

static inline void add(void* obj) { fn_1_2D6E8(lbl_1_bss_967C, obj); }

static inline void set4(f32* d, const f32* s, f32 w) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = w;
}

static inline void rotation(Quat& q, f32 angle, const f32* axis, f32 w) {
    q.pad[0] = q.pad[1] = q.pad[2] = 0.0f;
    q.s = (f32)cos(angle);
    set4(q.v, axis, w);
    f32 s = (f32)sin(angle);
    q.v[0] *= s;
    q.v[1] *= s;
    q.v[2] *= s;
}

// Rotates v.xyz by the transpose of the matrix built from q.
static inline void rotate(f32* v, const Quat& q) {
    f32 m[4][4];
    fn_1_2F15F8(m, &q);
    f32 x = v[0], y = v[1], z = v[2];
    v[0] = m[2][0] * z + (m[0][0] * x + m[1][0] * y);
    v[1] = m[2][1] * z + (m[0][1] * x + m[1][1] * y);
    v[2] = m[2][2] * z + (m[0][2] * x + m[1][2] * y);
}

// Four corners of the strip from the body's position to pos, widened along axis.
static inline void strip(Vec4* quad, const u8* xf, const f32* pos, const f32* axis) {
    s32 i;
    f32 k = lbl_1_rodata_15744;
    for (i = 0; i < 4; i++) {
        quad[1].v[i] = F32AT(xf, 0x30 + i * 4);
        quad[2].v[i] = pos[i];
    }
    quad[0] = quad[1];
    quad[3] = quad[2];
    for (i = 0; i < 3; i++) {
        f32 ext = k * axis[i];
        quad[0].v[i] -= ext;
        quad[3].v[i] -= ext;
    }
}

static inline void transformRot(Quat& q, const u8* xf) {
    q.pad[0] = q.pad[1] = q.pad[2] = 0.0f;
    q.s = F32AT(xf, 0x40);
    for (s32 i = 0; i < 4; i++) {
        q.v[i] = F32AT(xf, 0x50 + i * 4);
    }
}

// The kart's body block and a copy of its forward vector.
static inline u8* heading(void* ent, f32* dir) {
    u8* body = (u8*)PTRAT(PTRAT(PTRAT(ent, 0x78), 0x2C), 0x0);
    for (s32 i = 0; i < 4; i++) {
        dir[i] = F32AT(body, 0x10 + i * 4);
    }
    return body;
}

// Scales dir by speed, places the start point and builds the spawn quad.
static inline void launch(void* self, u8* body, f32* dir, f32 speed, f32 scale,
                          Vec4* quad, Quat* rots) {
    s32 i;
    for (i = 0; i < 3; i++) {
        dir[i] *= speed;
    }
    u8* xf = (u8*)PTRAT(body, 0x94);
    f32 pos[4];
    for (i = 0; i < 4; i++) {
        pos[i] = F32AT(xf, 0x30 + i * 4);
    }
    transformRot(rots[1], xf);
    fn_1_DB8D8(self, pos, &rots[1], dir, scale);
    xf = (u8*)PTRAT(body, 0x94);
    strip(quad, xf, pos, (f32*)(body + 0x20));
    transformRot(rots[0], xf);
}

// Box centred on the object, spanned by its rotated half extents.
static inline void* box(void* mgr, void* self, f32* size) {
    f32 center[3];
    Quat q;
    f32 half[4];
    f32 axisX[4], axisY[4], axisZ[4];  // fn_1_17D24 also writes [3]
    f32 cornerX[3], cornerY[3], cornerZ[3];
    s32 i;

    transformRot(q, (u8*)self);
    fn_1_17E3C(half, &q, size);
    for (i = 0; i < 3; i++) {
        center[i] = F32AT(self, 0x10 + i * 4) - lbl_1_rodata_15718 * half[i];
        axisX[i] = axisY[i] = axisZ[i] = lbl_1_rodata_15728;
    }
    axisX[0] = size[0];
    axisY[1] = size[1];
    axisZ[2] = size[2];
    fn_1_17D24((f32*)&q, axisX);
    fn_1_17D24((f32*)&q, axisY);
    fn_1_17D24((f32*)&q, axisZ);
    for (i = 0; i < 3; i++) {
        cornerZ[i] = center[i] + axisZ[i];
        cornerY[i] = center[i] + axisY[i];
        cornerX[i] = center[i] + axisX[i];
    }
    void* obj = fn_1_13A638(PTRAT(mgr, 0x0), center, cornerX, cornerY, cornerZ, self);
    fn_1_13B048(PTRAT(mgr, 0x10), obj);
    return obj;
}

extern "C" {

// Fires one projectile at a random heading.
void fn_1_DA288(void* self, void* ent) {
    f32 dir[4];
    u8* body = heading(ent, dir);
    f32* axis = (f32*)(body + 0x20);

    Quat q;
    rotation(q, lbl_1_rodata_15718 * -rng()->frand(lbl_1_rodata_15758), axis, axis[3]);
    rotate(dir, q);

    u8* cfg = (u8*)lbl_1_bss_3ECF0;
    f32 speed = F32AT(cfg, 0x44) + rng()->frand(F32AT(cfg, 0x48));
    Quat rots[2];
    Vec4 quad[4];
    launch(self, body, dir, speed,
           lbl_1_rodata_15718 * F32AT(lbl_1_bss_3ECF0, 0x30), quad, rots);
    add(fn_1_CA438(pool(), ent, quad, rots));
}

// Script handler: re-creates the placed element whose id is key.
s32 fn_1_DA6D4(void* self, s32 key) {
    void* h = fn_1_196CF0(PTRAT(lbl_1_bss_2C318, 0x4), lbl_1_bss_4A1B8, 0);
    if (h == 0 || fn_8005A5AC(h, lbl_1_bss_4A1B8) == 0) {
        h = 0;
    }
    void* list = PTRAT(h, 0x8);
    s32 found = -1;
    for (s32 i = 0; i < S32AT(list, 0x8); i++) {
        if (key == S32AT(PTRAT(list, 0x10), i * 0x20)) {
            found = i;
        }
    }
    fn_1_D8734(self, (u8*)PTRAT(list, 0x10) + found * 0x20);
    return 1;
}

// Fires one projectile at a random heading inside [lo, hi] degrees.
void fn_1_DA7A4(void* self, void* ent, s32 handle, f32 lo, f32 hi) {
    f32 dir[4];
    u8* body = heading(ent, dir);
    f32* axis = (f32*)(body + 0x20);

    Quat q;
    rotation(q,
             lbl_1_rodata_15718 * (lbl_1_rodata_1575C * (rng()->frand(hi - lo) + lo)),
             axis, axis[3]);
    rotate(dir, q);

    u8* cfg = (u8*)lbl_1_bss_3ECF0;
    f32 speed = F32AT(cfg, 0x78) + rng()->frand(F32AT(cfg, 0x7C));
    Quat rots[2];
    Vec4 quad[4];
    launch(self, body, dir, speed, lbl_1_rodata_15718, quad, rots);
    add(fn_1_C42D4(pool(), ent, quad, rots, handle));
}

// Cube of side size around the object.
void* fn_1_DABF4(void* mgr, void* self, f32 size) {
    f32 v[3];
    v[0] = v[1] = v[2] = size;
    return box(mgr, self, v);
}

// As fn_1_DABF4 with one extent per axis.
void* fn_1_DAE4C(void* mgr, void* self, f32* size) {
    f32 v[4];
    for (s32 i = 0; i < 4; i++) {
        v[i] = size[i];
    }
    return box(mgr, self, v);
}

}  // extern "C"
