// ig unit .text 0x8011F838-0x80120EEC: a render-to-texture effect (shadow/blur pass).
// fn_8011F838 builds the blur quads, fn_8011FCD0 sets up the passes, fn_801203CC
// renders and blurs, fn_80120754/fn_80120890 composite, fn_80120E34 is the per-frame entry.

#include "dolphin/types.h"
#include "ig/ig_object.h"

typedef igRef<igObject> Ref;

struct Vec3 { f32 x, y, z; };
struct Vec4 { f32 x, y, z, w; };
struct M44 { f32 m[16]; };
struct UvTable { s32 v[6][4]; };   // {u0, v0, du, dv} per quad vertex
struct Offset { f32 x, y; };

struct List {
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    void** data;
};

/* Members named only where their role is clear; the rest by offset. */
struct Self {
    u8 _00[0x1C];
    List* _1C;
    Vec3 pos;               /* 0x20 */
    Vec3 dir;               /* 0x2C */
    f32 fov;                /* 0x38 */
    List* _3C;
    u8 _40[4];
    f32 _44;
    s32 width;              /* 0x48 */
    s32 height;             /* 0x4C */
    u8 _50[8];
    void* _58;
    void* _5C;
    u8* _60;
    u8* _64;
    s32 ready;              /* 0x68 */
    u8* _6C;
    u8 _70[4];
    void* _74;
    u8 _78;
    u8 _79[3];
    f32 nearZ;              /* 0x7C */
    f32 farZ;               /* 0x80 */
    Vec3 up;                /* 0x84 */
    u8* _90;
    u8 _94;
    u8 _95;
    u8 _96[2];
    u8* _98;
    u8* _9C;
    u8* _A0;
    void* _A4;
    u8* _A8;
    u8* _AC;
    u8* _B0;
    void* _B4;
    u8* _B8;
    u8* _BC;
    void* _C0;
    void* _C4;
    u8* camera;             /* 0xC8 */
    void* _CC;
    u8 ortho;               /* 0xD0 */
    u8 _D1[3];
    f32 _D4, _D8, _DC, _E0; /* ortho bounds */
    void* _E4;
    void* _E8;
    u8 _EC;
};

struct Context {
    u8 _00[0x20];
    void* _20;
    u8 _24[0x10];
    u8* state;              /* 0x34 */
    u8 _38[0xC];
    void* manager;          /* 0x44 */
    u8 _48[0x5C];
    M44 _A4;
};

extern "C" {
extern const UvTable lbl_801E7D24;
extern const Offset lbl_801E7CE4[];
extern void* lbl_80240E98[];
extern void* lbl_80241318[];
extern igMetaObject* lbl_80239358;

double ceil(double x);
igObject* fn_8009001C(void* pool);
void fn_8005B9F8(void* list, void* value);
void fn_80097578(void* self, void* value, s32 index);
void fn_800A66FC(void* m);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void fn_800A6EE0(void* m, void* v);
void fn_800A7088(void* m, void* t);
void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_800A7A00(void* out, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);
void* fn_800AE070(void* vec, s32 format);
void fn_800AE3C0(Vec4* out, s32 format, u32 packed);
void fn_800F77D4(void* state, void* elem);
void fn_800F787C(void* state, void* elem);
void fn_800F7A50(void* state, void* elem);
void fn_800F7B0C(void* state, void* elem);
void fn_8011F318(Self* self);
void fn_80129668(void* manager, void* node, void* state);
void fn_8012AF7C(void* manager, void* node, void* state);
void fn_8012B7F0(void* manager, s32 a, s32 b);
void fn_8012B8F8(void* manager);
s32 fn_80136080(void* context, void* item);

Ref fn_8011F838(s32 width, s32 height, s32* border);
void fn_8011FCD0(Self* self);
void* fn_801203CC(Self* self, Context* ctx);
void fn_80120754(Self* self, Context* ctx, void* image);
void fn_80120890(Self* self, Context* ctx, void* image);
void fn_801209C8(Self* self, Context* ctx, void* image);
void fn_80120A50(Self* self, Context* ctx);
void fn_80120AC4(Self* self, Context* ctx);
void fn_80120B24(Self* self, Context* ctx);
void fn_80120BA0(Self* self, Context* ctx);
void fn_80120C0C(Self* self, void* src, void* view, void* proj, void* out);
void fn_80120CEC(Self* self, void* src);
}

/* Virtual call through the object's mwcc vtable, at the retail byte offset. */
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])
typedef void (*VfnV)(void*);
typedef void (*VfnI)(void*, s32);
typedef void (*VfnP)(void*, void*);
typedef void (*VfnII)(void*, s32, s32);
typedef void (*VfnIP)(void*, s32, void*);

#define I32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))
#define G(off) (g[(off) / 4])

/* Counted-reference assignment into an object field. */
static inline void assign(void* owner, s32 off, void* value) {
    if (value)
        ((igObject*)value)->addRef();
    igObject* old = (igObject*)PTR(owner, off);
    if (old)
        old->release();
    PTR(owner, off) = value;
}

#pragma auto_inline off

extern "C" Ref fn_8011F838(s32 width, s32 height, s32* border) {
    struct { f32 gain; s32 taps; f32 radius; } blur = {1.0f, 8, 1.0f};
    UvTable uvs = lbl_801E7D24;
    f32 pos[6][3] = {{-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f},
                     {1.0f, 1.0f, 0.0f},   {-1.0f, 1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}};
    s32 taps = blur.taps;
    Ref geom;
    geom._p = fn_8009001C(0);

    u32 format = 0;
    format |= 1;
    format |= 4;
    format &= ~0x000F0000;
    format |= 0x00010000;
    ((void (*)(void*, u32*, s32, s32, s32))VFN(geom._p, 0x74))(geom._p, &format, taps * 6, 0, 0);
    ((void (*)(void*, s32, s32, s32))VFN(geom._p, 0x90))(geom._p, 3, taps * 2, 0);

    Vec4 color;
    color.x = color.y = color.z = 1.01f / (f32)taps;
    color.w = blur.gain;

    for (s32 i = 0; i < taps; i++) {
        f32 ox = 6.0f * lbl_801E7CE4[i].x * blur.radius;
        f32 oy = 6.0f * lbl_801E7CE4[i].y * blur.radius;
        f32 invW = 1.0f / (f32)width;
        f32 invH = 1.0f / (f32)height;
        if (ox > (f32)*border)
            *border = (s32)(f32)ceil(ox) + 1;
        if (oy > (f32)*border)
            *border = (s32)(f32)ceil(oy) + 1;
        f32 du = ox * invW;
        f32 dv = oy * invH;
        for (s32 j = 0; j < 6; j++) {
            s32 index = i * 6 + j;
            void* verts = PTR(geom._p, 0xC);
            ((VfnIP)VFN(verts, 0x68))(verts, index, pos[j]);
            verts = PTR(geom._p, 0xC);
            ((VfnIP)VFN(verts, 0x9C))(verts, index, &color);
            f32 uv[2];
            uv[0] = du * (f32)uvs.v[j][2] + (f32)uvs.v[j][0];
            uv[1] = 1.0f - (dv * (f32)uvs.v[j][3] + (f32)uvs.v[j][1]);
            verts = PTR(geom._p, 0xC);
            ((void (*)(void*, s32, s32, f32*))VFN(verts, 0xBC))(verts, 0, index, uv);
        }
    }
    return geom;
}

extern "C" void fn_8011FCD0(Self* self) {
    s32 border = 1;
    Ref geom(fn_8011F838(self->width, self->height, &border));

    fn_8005B9F8(PTR(self->_6C, 0x20), geom._p);
    ((VfnII)VFN(self->_6C, 0x64))(self->_6C, 4, 1);
    I32(self->_98, 0x28) = self->width;
    I32(self->_98, 0x2C) = self->height;
    I32(self->_A8, 0x28) = self->width;
    I32(self->_A8, 0x2C) = self->height;
    ((void (*)(void*, s32, s32, s32, s32, f32, f32))VFN(self->_C0, 0x74))(
        self->_C0, 0, 0, self->width, self->height, 0.0f, 1.0f);
    ((VfnI)VFN(self->_BC, 0x6C))(self->_BC, 7);
    ((VfnI)VFN(self->_BC, 0x64))(self->_BC, self->width);
    ((VfnI)VFN(self->_BC, 0x68))(self->_BC, self->height);
    I32(self->_B8, 0x2C) = self->width;
    I32(self->_B8, 0x30) = self->height;
    ((void (*)(void*, s32, s32, s32, s32, f32, f32))VFN(self->_C4, 0x74))(
        self->_C4, border, border, self->width - border * 2, self->height - border * 2, 0.0f, 1.0f);
    fn_800A786C(self->_64 + 0xC, -1.0f, 1.0f, -1.0f, 1.0f, -8.0f, 8.0f);

    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Vec3 eye = {0.0f, 0.0f, 5.0f};
    fn_800A7B64(self->_60 + 0xC, &eye, &target, &up);

    U8AT(self->_90, 0x52) = 1;
    ((VfnI)VFN(self->_A0, 0x74))(self->_A0, 1);
    ((VfnI)VFN(self->_A0, 0x78))(self->_A0, 1);
    ((VfnI)VFN(self->_A0, 0x7C))(self->_A0, 0);
    ((VfnI)VFN(self->_A0, 0x80))(self->_A0, 0);
    ((VfnI)VFN(self->_A4, 0x58))(self->_A4, 0);
    ((VfnP)VFN(self->_A4, 0x78))(self->_A4, self->_A0);

    I32(self->_B8, 0xC) = 1;
    assign(self->_B8, 0x14, self->_BC);
    assign(self->_B8, 0x18, self->_A0);
    I32(self->_B8, 0x1C) = 0;
    I32(self->_B8, 0x20) = 0;
    I32(self->_B8, 0x24) = 0;
    I32(self->_B8, 0x28) = 0;
    assign(self->_B8, 0x10, lbl_80241318[0]);
    I32(lbl_80241318[0], 0xC) = 2;
    U8AT(lbl_80241318[0], 0x18) = 1;
    I32(lbl_80241318[0], 0x14) = -1;
    I32(lbl_80241318[0], 0x24) = 1;

    fn_80097578(self->_A0, self->_BC, 0);
    I32(self->_A0, 0x2C) = 3;
    I32(self->_B0, 0x2C) = 3;
    ((VfnI)VFN(self->_B0, 0x74))(self->_B0, 1);
    ((VfnI)VFN(self->_B0, 0x78))(self->_B0, 1);
    ((VfnI)VFN(self->_B0, 0x7C))(self->_B0, 0);
    ((VfnI)VFN(self->_B0, 0x80))(self->_B0, 0);
    ((VfnI)VFN(self->_B4, 0x58))(self->_B4, 0);
    ((VfnP)VFN(self->_B4, 0x78))(self->_B4, self->_B0);

    U8AT(self->_98, 0x18) = 1;
    I32(self->_98, 0x14) = -1;
    I32(self->_98, 0x24) = 2;
    I32(self->_98, 0xC) = 1;
    I32(self->_98, 0x10) = 0;
    assign(self->_98, 0x20, self->_A0);
    ((VfnP)VFN(self->_E4, 0x74))(self->_E4, self->_A0);
    assign(self->_9C, 0xC, self->_98);
    I32(self->_98, 0x38) = 0;
    I32(self->_98, 0x3C) = 0;

    U8AT(self->_A8, 0x18) = 1;
    I32(self->_A8, 0x14) = -1;
    I32(self->_A8, 0x24) = 2;
    I32(self->_A8, 0xC) = 1;
    I32(self->_A8, 0x10) = 0;
    assign(self->_A8, 0x20, self->_B0);
    ((VfnP)VFN(self->_E8, 0x74))(self->_E8, self->_B0);
    assign(self->_AC, 0xC, self->_A8);
    I32(self->_A8, 0x38) = 0;
    I32(self->_A8, 0x3C) = 0;
    ((VfnI)VFN(self->_CC, 0x58))(self->_CC, 1);
}

extern "C" void* fn_801203CC(Self* self, Context* ctx) {
    if (!self->_95)
        return self->_A4;

    u8* state = ctx->state;
    void** g = lbl_80240E98;
    fn_8012B7F0(ctx->manager, 0, 1);
    Vec4 color;
    color.x = color.y = color.z = self->_44;
    color.w = 1.0f;
    ((VfnP)VFN(self->_74, 0x74))(self->_74, &color);

    fn_800F7A50(state, self->_C0);
    fn_80129668(ctx->manager, G(0x4B0), state);
    fn_800F7B0C(state, self->_C0);
    fn_800F7A50(state, G(0x4A0));
    fn_800F7A50(state, G(0x4BC));
    fn_800F7A50(state, G(0x48C));
    fn_800F77D4(state, self->_58);
    fn_800F77D4(state, self->_5C);
    fn_800F7A50(state, self->_74);
    fn_800F7A50(state, self->_C4);
    fn_80120BA0(self, ctx);
    fn_800F7B0C(state, self->_C4);
    fn_800F7B0C(state, self->_74);
    fn_800F787C(state, self->_5C);
    fn_800F787C(state, self->_58);
    fn_800F7B0C(state, G(0x48C));
    fn_800F7B0C(state, G(0x4BC));
    fn_800F7B0C(state, G(0x4A0));

    void* result = self->_A4;
    if (self->_78) {
        fn_800F7A50(state, G(0x480));
        fn_80129668(ctx->manager, self->_B8, state);
        fn_800F7A50(state, self->_C0);
        fn_80129668(ctx->manager, G(0x4B4), state);
        fn_800F7B0C(state, G(0x480));
        fn_800F7A50(state, G(0x494));
        fn_800F7A50(state, G(0x498));
        fn_800F7A50(state, G(0x4BC));
        fn_800F7A50(state, G(0x484));
        fn_800F7A50(state, self->_A4);
        fn_800F7A50(state, G(0x4C8));
        fn_800F7A50(state, self->_60);
        fn_800F7A50(state, self->_64);
        fn_800F7A50(state, G(0x4A0));
        fn_8012AF7C(ctx->manager, self->_6C, state);
        fn_800F7B0C(state, self->_C0);
        fn_800F7B0C(state, G(0x4A0));
        fn_800F7B0C(state, self->_64);
        fn_800F7B0C(state, self->_60);
        fn_800F7B0C(state, G(0x4C8));
        fn_800F7B0C(state, self->_A4);
        fn_800F7B0C(state, G(0x484));
        fn_800F7B0C(state, G(0x4BC));
        fn_800F7B0C(state, G(0x498));
        fn_800F7B0C(state, G(0x494));
    }

    fn_800F7A50(state, G(0x480));
    fn_80129668(ctx->manager, self->_B8, state);
    fn_800F7B0C(state, G(0x480));

    /* Copy the colour of the current material attribute into the G(0x4B8) node. */
    void** entries = (void**)PTR(PTR(state, 0x10), 0x10);
    void* entry = entries[((u32*)PTR(state, 0x44))[I32(lbl_80239358, 8)]];
    Vec4 attr;
    fn_800AE3C0(&attr, 1, I32(PTR(entry, 0x14), 0x3C));
    void* node = G(0x4B8);
    F32AT(node, 0x10) = attr.x;
    F32AT(node, 0x14) = attr.y;
    F32AT(node, 0x18) = attr.z;
    F32AT(node, 0x1C) = attr.w;
    PTR(node, 0x3C) = fn_800AE070(&attr, 1);

    fn_800F7A50(state, self->_C0);
    fn_80129668(ctx->manager, G(0x4B8), state);
    fn_800F7B0C(state, self->_C0);
    fn_8012B8F8(ctx->manager);
    return result;
}

extern "C" void fn_80120754(Self* self, Context* ctx, void* image) {
    void** g = lbl_80240E98;
    u8* state = ctx->state;
    ((VfnP)VFN(self->_CC, 0x78))(self->_CC, PTR(image, 0xC));
    ((VfnI)VFN(self->_90, 0x58))(self->_90, 1);
    fn_800F7A50(state, G(0x488));
    fn_800F7A50(state, self->_CC);
    fn_800F7A50(state, G(0x4C4));
    fn_800F7A50(state, G(0x4CC));
    fn_800F7A50(state, self->_90);
    fn_800F7A50(state, G(0x4D4));
    fn_800F77D4(state, G(0x484));
    fn_800F77D4(state, G(0x4DC));
    fn_80120B24(self, ctx);
    fn_800F787C(state, G(0x4DC));
    fn_800F787C(state, G(0x484));
    fn_800F7B0C(state, G(0x4D4));
    fn_800F7B0C(state, self->_90);
    fn_800F7B0C(state, G(0x4CC));
    fn_800F7B0C(state, G(0x4C4));
    fn_800F7B0C(state, self->_CC);
    fn_800F7B0C(state, G(0x488));
}

extern "C" void fn_80120890(Self* self, Context* ctx, void* image) {
    u8* state = ctx->state;
    void** g = lbl_80240E98;
    if (self->_94)
        fn_80120B24(self, ctx);
    fn_800F7A50(state, G(0x484));
    fn_800F7A50(state, image);
    fn_800F7A50(state, G(0x4C0));
    fn_800F7A50(state, G(0x4C8));
    fn_800F7A50(state, self->_90);
    fn_800F7A50(state, G(0x4D0));
    fn_800F7A50(state, G(0x498));
    fn_800F7A50(state, G(0x490));
    fn_800F7A50(state, G(0x4D8));
    fn_80120B24(self, ctx);
    fn_800F7B0C(state, G(0x4D8));
    fn_800F7B0C(state, G(0x490));
    fn_800F7B0C(state, G(0x498));
    fn_800F7B0C(state, G(0x4D0));
    fn_800F7B0C(state, self->_90);
    fn_800F7B0C(state, G(0x4C8));
    fn_800F7B0C(state, G(0x4C0));
    fn_800F7B0C(state, image);
    fn_800F7B0C(state, G(0x484));
}

extern "C" void fn_801209C8(Self* self, Context* ctx, void* image) {
    s32 count = ((s32 (*)(void*, s32))VFN(ctx->_20, 0x50))(ctx->_20, 8);
    if (self->_94 && count > 1)
        fn_80120754(self, ctx, image);
    else
        fn_80120890(self, ctx, image);
}

extern "C" void fn_80120A50(Self* self, Context* ctx) {
    void* image = fn_801203CC(self, ctx);
    fn_8012B7F0(ctx->manager, 0, 0);
    fn_801209C8(self, ctx, image);
    fn_80120AC4(self, ctx);
    fn_8012B8F8(ctx->manager);
}

extern "C" void fn_80120AC4(Self* self, Context* ctx) {
    if (self->_EC) {
        fn_80129668(ctx->manager, self->_E4, ctx->state);
        fn_80129668(ctx->manager, self->_E8, ctx->state);
    }
}

extern "C" void fn_80120B24(Self* self, Context* ctx) {
    s32 count = self->_1C ? self->_1C->count : 0;
    for (s32 i = 0; i < count; i++)
        fn_80136080(ctx, self->_1C->data[i]);
}

extern "C" void fn_80120BA0(Self* self, Context* ctx) {
    s32 count = self->_3C->count;
    for (s32 i = 0; i < count; i++)
        fn_80136080(ctx, self->_3C->data[i]);
}

extern "C" void fn_80120C0C(Self* self, void* src, void* view, void* proj, void* out) {
    fn_800A6E3C(out, src);
    fn_800A67F4(out, out, view);
    fn_800A67F4(out, out, proj);
    M44 bias;
    fn_800A66FC(&bias);
    Vec3 offset;
    offset.x = 0.5f;
    offset.y = -0.5f;
    offset.z = 0.0f;
    fn_800A7088(&bias, &offset);
    Vec3 scale;
    scale.z = 1.0f;
    scale.x = scale.y = 0.5f;
    fn_800A6EE0(&bias, &scale);
    fn_800A67F4(out, out, &bias);
}

extern "C" void fn_80120CEC(Self* self, void* src) {
    Vec3 target;
    target.x = self->pos.x + self->dir.x;
    target.y = self->pos.y + self->dir.y;
    target.z = self->pos.z + self->dir.z;
    M44 view, proj, tex;
    fn_800A7B64(&view, &self->pos, &target, &self->up);
    if (self->ortho) {
        fn_800A786C(&proj, self->_E0, self->_DC, self->_D8, self->_D4, self->nearZ, self->farZ);
    } else {
        f32 angle = 0.017453292f * (2.0f * self->fov);
        fn_800A7A00(&proj, angle, angle, 1.0f, self->nearZ, self->farZ);
    }
    ((VfnP)VFN(self->_58, 0x74))(self->_58, &view);
    ((VfnP)VFN(self->_5C, 0x74))(self->_5C, &proj);
    fn_80120C0C(self, src, &view, &proj, &tex);
    ((VfnP)VFN(self->_90, 0x74))(self->_90, &tex);
}

extern "C" void fn_80120E34(Self* self, Context* ctx) {
    if (self->ready == 0) {
        fn_8011F318(self);
        fn_8011FCD0(self);
        self->ready = 1;
    }
    if (self->camera) {
        u8* camera = self->camera;
        self->pos.x = F32AT(camera, 0x74);
        self->pos.y = F32AT(camera, 0x78);
        self->pos.z = F32AT(camera, 0x7C);
        camera = self->camera;
        self->dir.x = F32AT(camera, 0x80);
        self->dir.y = F32AT(camera, 0x84);
        self->dir.z = F32AT(camera, 0x88);
        self->fov = F32AT(self->camera, 0x60);
    }
    fn_80120CEC(self, &ctx->_A4);
    fn_80120A50(self, ctx);
}

#pragma auto_inline reset
