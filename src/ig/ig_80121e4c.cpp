// ig unit .text 0x80121E4C-0x80123A58: a second render-to-texture effect (see ig_8011f838.cpp).
// fn_80121E4C/fn_801220A0 build the 8/16-bit ramp images, fn_801222F8 sets the shared state
// nodes, fn_80122920 the per-effect nodes, fn_80122FAC composites, fn_80123878 is the per-frame entry.

#include "dolphin/types.h"
#include "ig/ig_object.h"

typedef igRef<igObject> Ref;

struct Vec3 { f32 x, y, z; };
struct Vec4 { f32 x, y, z, w; };
struct M44 { f32 m[16]; };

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
    u8 ready;               /* 0x20 */
    u8 _21[3];
    Vec3 pos;               /* 0x24 */
    Vec3 dir;               /* 0x30 */
    f32 fov;                /* 0x3C */
    f32 nearZ;              /* 0x40 */
    f32 farZ;               /* 0x44 */
    Vec3 up;                /* 0x48 */
    List* _54;
    u8 _58[4];
    void* _5C;
    void* _60;
    u8* _64;
    u8* _68;
    f32 offset;             /* 0x6C */
    Vec4 color;             /* 0x70 */
    s32 width;              /* 0x80 */
    s32 height;             /* 0x84 */
    s32 mode;               /* 0x88: 0 = 8 bit, 1 = 16 bit */
    u8 active;              /* 0x8C */
    u8 _8D[3];
    u8* _90;
    u8* _94;
    u8* _98;
    u8* _9C;
    u8* _A0;
    u8* _A4;
    u8* _A8;
    u8* _AC;
    u8* _B0;
    u8 _B4[4];
    u8* _B8;
    u8* _BC;
    u8* camera;             /* 0xC0 */
    u8 _C4[8];
    void* _CC;
    u8 ortho;               /* 0xD0 */
    u8 _D1[3];
    f32 _D4, _D8, _DC, _E0; /* ortho bounds */
    u8* _E4;
};

struct Context {
    u8 _00[0x34];
    void* state;            /* 0x34 */
    u8 _38[0xC];
    void* manager;          /* 0x44 */
    u8 _48[0x5C];
    M44 _A4;
};

struct Handler { void* meta; void* fn; };

extern "C" {
extern const s32 lbl_801E7DC0[];    // image format per mode
extern const s32 lbl_801E7DCC[];    // bits per mode
extern const f32 lbl_801E7DD8[];    // ramp scale per mode
extern const Handler lbl_801E7E24[];
extern char lbl_8021A678[];         // "RampImage8"
extern char lbl_8021A684[];         // "RampImage16"
extern void* lbl_802333A8;          // string pool
extern igMetaObject* lbl_8023973C;
extern M44 lbl_80239A30;            // identity
extern igMetaObject* lbl_8023F1F0;
extern igMetaObject* lbl_8023F718;
extern void* lbl_8023F720;
extern igMetaObject* lbl_80240328;
extern igMetaObject* lbl_80240948;
extern igMetaObject* lbl_80240A58;
extern igMetaObject* lbl_80241B88;
extern igMetaObject* lbl_80241BE0;
extern void* lbl_80241A50;
extern void* lbl_80241A54;
extern void* lbl_80241A58[];        // shared state nodes
extern igObject* lbl_80241AEC;      // cached ramp textures
extern void* lbl_80241AF0[];        // [0] 16-bit ramp, [1..3] more state nodes

void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
igU32 fn_80046988(s32 size);
void* fn_800569BC(void* self, s32 index);
s32 fn_80056A68(void* self);
void fn_8005A488(void* self, void* unused, s32 type);
void fn_8006BD54(void* block, void* header);
void fn_80097578(void* self, void* value, s32 index);
igObject* fn_80097A64(void* pool);
void fn_80099328(void* self, s32 which, s32 value);
void fn_800A66FC(void* m);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void fn_800A6EE0(void* m, void* v);
void fn_800A7088(void* m, void* t);
void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_800A7A00(void* out, f32 a, f32 b, f32 c, f32 d, f32 e);
void fn_800A7B64(void* out, const Vec3* eye, const Vec3* target, const Vec3* up);
void* fn_800AE070(void* vec, s32 format);
void fn_800C85F0(void* obj, char** name);
igObject* fn_800CC6E4(void* pool);
void** fn_800E02FC();
void fn_800F77D4(void* state, void* elem);
void fn_800F787C(void* state, void* elem);
void fn_800F7A50(void* state, void* elem);
void fn_800F7B0C(void* state, void* elem);
void fn_801003E4();
void fn_80129668(void* manager, void* node, void* state);
void fn_8012B7F0(void* manager, s32 a, s32 b);
void fn_8012B8F8(void* manager);
s32 fn_80136080(void* context, void* item);
void* fn_801361E0(void* list, void* object, void* handler);
s32 fn_801362B8(void* self, void* node);

Ref fn_80121E4C();
Ref fn_801220A0();
void fn_801222F8();
void fn_80122920(Self* self);
void fn_80122FAC(Self* self, Context* ctx);
void fn_80123228(Self* self, Context* ctx);
void fn_801232A4(Self* self, void* src);
void fn_801235A8();
void fn_801237F8(Self* self, const Vec4* color);
}

/* Virtual call through the object's mwcc vtable, at the retail byte offset. */
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])
typedef void (*VfnV)(void*);
typedef void (*VfnI)(void*, s32);
typedef void (*VfnP)(void*, void*);
typedef void (*VfnIII)(void*, s32, s32, s32, s32);
typedef void (*VfnView)(void*, s32, s32, s32, s32, f32, f32);
#define CALLI(obj, off, a) (((VfnI)VFN(obj, off))(obj, a))
#define CALLP(obj, off, a) (((VfnP)VFN(obj, off))(obj, a))

#define I32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))

/* The shared nodes, by their offset from the unit's .bss base (0x802413D8). */
#define G(off) (lbl_80241A58[((off) - 0x680) / 4])
#define H(off) (lbl_80241AF0[((off) - 0x718) / 4])

/* Counted-reference assignment into an object field. */
static inline void assign(void* owner, s32 off, void* value) {
    if (value)
        ((igObject*)value)->addRef();
    igObject* old = (igObject*)PTR(owner, off);
    if (old)
        old->release();
    PTR(owner, off) = value;
}

/* Interns `text` and gives the image that name. */
static inline void setName(void* image, const char* text) {
    char* name;
    if (text == 0) {
        name = 0;
    } else {
        if (lbl_802333A8 == 0) {
            void* p = (void*)fn_80046988(0x10);
            if (p)
                p = fn_8004679C(p);
            lbl_802333A8 = p;
        }
        name = fn_800468DC(lbl_802333A8, text);
    }
    fn_800C85F0(image, &name);
    if (name) {
        u32* header = (u32*)(name - 8);
        if (--header[1] == 0)
            fn_8006BD54((void*)header[0], header);
    }
}

static inline igObject* makeImage(const char* text, s32 width, s32 format) {
    igObject* image = fn_800CC6E4(0);
    setName(image, text);
    CALLI(image, 0x64, width);
    CALLI(image, 0x68, width);
    CALLI(image, 0x6C, format);
    ((VfnV)VFN(image, 0x70))(image);
    return image;
}

static inline igObject* makeTexture(igObject* image) {
    igObject* tex = fn_80097A64(0);
    fn_80097578(tex, image, 0);
    CALLI(tex, 0x7C, 0);
    CALLI(tex, 0x80, 1);
    CALLI(tex, 0x78, 0);
    CALLI(tex, 0x74, 0);
    return tex;
}

#pragma auto_inline off

extern "C" Ref fn_80121E4C() {
    if (lbl_80241AEC)
        return Ref(lbl_80241AEC);
    Ref image;
    image._p = makeImage(lbl_8021A678, 0x10, lbl_801E7DC0[0]);
    u8* data = (u8*)PTR(image._p, 0x34);
    for (s32 i = 0; i < 0x100; i++)
        data[i] = (u8)(((i & 0xF) << 4) | ((i >> 4) & 0xF));
    lbl_80241AEC = makeTexture(image._p);
    return Ref(lbl_80241AEC);
}

extern "C" Ref fn_801220A0() {
    if (lbl_80241AF0[0])
        return Ref((igObject*)lbl_80241AF0[0]);
    Ref image;
    image._p = makeImage(lbl_8021A684, 0x100, lbl_801E7DC0[1]);
    u16* data = (u16*)PTR(image._p, 0x34);
    for (s32 i = 0; i < 0x10000; i++)
        data[i] = (u16)i;
    lbl_80241AF0[0] = makeTexture(image._p);
    return Ref((igObject*)lbl_80241AF0[0]);
}

/* Attribute pair: vtable +0x58 takes the texture unit / index, +0x74 the enable. */
static inline void setUnit(void* node, s32 unit, s32 enable) {
    CALLI(node, 0x58, unit);
    CALLI(node, 0x74, enable);
}

static inline void setEnable(void* node, s32 enable, s32 unit) {
    CALLI(node, 0x74, enable);
    CALLI(node, 0x58, unit);
}

extern "C" void fn_801222F8() {
    I32(G(0x680), 0xC) = 2;
    U8AT(G(0x680), 0x18) = 1;
    I32(G(0x680), 0x14) = -1;
    I32(G(0x680), 0x24) = 1;

    setUnit(G(0x68C), 0, 1);
    setUnit(G(0x694), 1, 1);
    setUnit(G(0x698), 2, 1);
    setUnit(G(0x69C), 3, 1);
    setUnit(G(0x6A0), 4, 1);
    setUnit(G(0x690), 0, 0);
    CALLI(G(0x684), 0x74, 0);

    *(f64*)((u8*)G(0x688) + 0x30) = 1.0;
    I32(G(0x688), 0xC) = 2;

    Vec4 white;
    white.x = white.y = white.z = white.w = 1.0f;
    void* node = G(0x6C0);
    *(Vec4*)((u8*)node + 0x10) = white;
    PTR(node, 0x3C) = fn_800AE070(&white, 1);
    I32(G(0x6C0), 0xC) = 3;

    setEnable(G(0x6C4), 5, 0);
    setEnable(G(0x6C8), 1, 0);
    setEnable(G(0x6CC), 1, 1);
    setEnable(G(0x6D0), 1, 2);
    setEnable(G(0x6D4), 1, 0);
    setEnable(G(0x6D8), 1, 1);
    setEnable(G(0x6DC), 1, 2);

    ((VfnIII)VFN(G(0x6E0), 0x74))(G(0x6E0), 0, 0, 0, 0);
    ((VfnIII)VFN(G(0x6E4), 0x74))(G(0x6E4), 0, 0, 0, 1);
    ((VfnIII)VFN(G(0x6E8), 0x74))(G(0x6E8), 1, 1, 1, 0);
    CALLI(G(0x6EC), 0x74, 0);

    I32(G(0x6A4), 0xC) = 0;
    CALLI(G(0x6A4), 0x58, 0);
    I32(G(0x6AC), 0xC) = 0x12;
    fn_80099328(G(0x6AC), 0, 3);
    CALLI(G(0x6AC), 0x58, 1);
    I32(G(0x6B4), 0xC) = 0x13;
    fn_80099328(G(0x6B4), 0, 3);
    CALLI(G(0x6B4), 0x58, 2);
    fn_80099328(G(0x6B0), 0, 3);
    CALLI(G(0x6B0), 0x58, 2);
    I32(G(0x6B0), 0xC) = 0x14;
    I32(G(0x6B8), 0xC) = 0x19;
    fn_80099328(G(0x6B8), 0, 0);
    CALLI(G(0x6B8), 0x58, 3);
    I32(G(0x6BC), 0xC) = 0x16;
    fn_80099328(G(0x6BC), 0, 0);
    CALLI(G(0x6BC), 0x58, 4);

    CALLI(H(0x71C), 0x74, 0);
    CALLI(H(0x71C), 0x78, 1);
    CALLI(H(0x71C), 0x58, 1);
    CALLI(H(0x720), 0x74, 0);
    CALLI(H(0x720), 0x78, 2);
    CALLI(H(0x720), 0x58, 2);

    /* Byte table at +0xC: four columns of four. */
    U8AT(H(0x724), 0xC) = 0;
    U8AT(H(0x724), 0x10) = 1;
    U8AT(H(0x724), 0x14) = 2;
    U8AT(H(0x724), 0x18) = 3;
    U8AT(H(0x724), 0xD) = 0;
    U8AT(H(0x724), 0x11) = 3;
    U8AT(H(0x724), 0x15) = 2;
    U8AT(H(0x724), 0x19) = 3;
    U8AT(H(0x724), 0xE) = 3;
    U8AT(H(0x724), 0x12) = 1;
    U8AT(H(0x724), 0x16) = 2;
    U8AT(H(0x724), 0x1A) = 3;
    U8AT(H(0x724), 0xF) = 0;
    U8AT(H(0x724), 0x13) = 1;
    U8AT(H(0x724), 0x17) = 2;
    U8AT(H(0x724), 0x1B) = 3;

    CALLI(G(0x708), 0x74, 1);
    CALLI(G(0x708), 0x78, 1);
}

extern "C" void fn_80122920(Self* self) {
    if (self->mode == 2)
        self->mode = 1;
    CALLI(self->_B8, 0x58, 1);

    Ref ramp;
    if (self->mode == 1) {
        Ref t(fn_801220A0());
        assign(&ramp, 0, t._p);
    } else if (self->mode == 0) {
        Ref t(fn_80121E4C());
        assign(&ramp, 0, t._p);
    }
    CALLP(self->_B8, 0x78, ramp._p);
    CALLI(self->_9C, 0x58, 0);
    CALLP(self->_9C, 0x78, self->_98);
    CALLI(self->_A0, 0x58, 1);
    CALLP(self->_A0, 0x78, self->_98);
    CALLI(self->_A4, 0x58, 2);
    CALLP(self->_A4, 0x78, self->_98);

    I32(self->_A8, 0xC) = 3;
    assign(self->_A8, 0x14, self->_AC);
    assign(self->_A8, 0x18, self->_98);
    I32(self->_A8, 0x1C) = 0;
    I32(self->_A8, 0x20) = 0;
    I32(self->_A8, 0x24) = 0;
    I32(self->_A8, 0x28) = 0;
    assign(self->_A8, 0x10, G(0x680));
    I32(self->_A8, 0x2C) = self->width;
    I32(self->_A8, 0x30) = self->height;

    CALLI(self->_AC, 0x64, self->width);
    CALLI(self->_AC, 0x68, self->height);
    CALLI(self->_AC, 0x6C, lbl_801E7DC0[self->mode]);
    CALLI(self->_98, 0x74, 0);
    CALLI(self->_98, 0x78, 0);
    CALLI(self->_98, 0x7C, 0);
    CALLI(self->_98, 0x80, 0);
    fn_80097578(self->_98, self->_AC, 0);
    I32(self->_98, 0x2C) = 3;
    if (fn_800E02FC())
        CALLP(self->_98, 0x54, fn_800E02FC());

    U8AT(self->_90, 0x18) = 1;
    I32(self->_90, 0x14) = -1;
    I32(self->_90, 0x24) = 2;
    I32(self->_90, 0xC) = 1;
    I32(self->_90, 0x10) = 0;
    assign(self->_90, 0x20, self->_98);
    I32(self->_90, 0x28) = self->width;
    I32(self->_90, 0x2C) = self->height;
    I32(self->_90, 0x3C) = 0;
    I32(self->_90, 0x38) = lbl_801E7DCC[self->mode];
    I32(self->_90, 0x30) = 0;
    I32(self->_90, 0x34) = 0;
    assign(self->_94, 0xC, self->_90);

    ((VfnView)VFN(self->_E4, 0x74))(self->_E4, 1, 1, self->width - 2, self->height - 2, 0.0f, 1.0f);
    ((VfnView)VFN(self->_B0, 0x74))(self->_B0, 0, 0, self->width, self->height, 0.0f, 1.0f);

    U8AT(self->_64, 0x52) = 1;
    U8AT(self->_68, 0x52) = 1;
    CALLI(self->_64, 0x58, 2);
    CALLI(self->_68, 0x58, 1);
    CALLI(self->_BC, 0x58, 2);
    fn_801237F8(self, &self->color);
}

extern "C" void fn_80122FAC(Self* self, Context* ctx) {
    fn_8012B7F0(ctx->manager, 0, 0);
    void* state = ctx->state;
    if (self->mode == 1) {
        fn_800F7A50(state, H(0x71C));
        fn_800F7A50(state, H(0x720));
        fn_800F7A50(state, H(0x724));
        fn_800F77D4(state, G(0x6B4));
    } else {
        fn_800F77D4(state, G(0x6B0));
    }
    fn_800F7A50(state, self->_BC);
    fn_800F7A50(state, G(0x694));
    fn_800F7A50(state, self->_B8);
    fn_800F7A50(state, G(0x6CC));
    fn_800F7A50(state, self->_68);
    fn_800F7A50(state, G(0x6D8));
    fn_800F77D4(state, G(0x6AC));
    fn_800F7A50(state, G(0x698));
    fn_800F7A50(state, self->_A4);
    fn_800F7A50(state, G(0x6D0));
    fn_800F7A50(state, self->_64);
    fn_800F7A50(state, G(0x6DC));
    fn_800F7A50(state, G(0x69C));
    fn_800F77D4(state, G(0x6B8));
    fn_800F7A50(state, G(0x6A0));
    fn_800F77D4(state, G(0x6BC));
    fn_80123228(self, ctx);
    fn_800F787C(state, G(0x6BC));
    fn_800F7B0C(state, G(0x6A0));
    fn_800F787C(state, G(0x6B8));
    fn_800F7B0C(state, G(0x69C));
    fn_800F7B0C(state, G(0x6DC));
    fn_800F7B0C(state, self->_64);
    fn_800F7B0C(state, G(0x6D0));
    fn_800F7B0C(state, self->_A4);
    fn_800F7B0C(state, G(0x698));
    fn_800F787C(state, G(0x6AC));
    fn_800F7B0C(state, G(0x6D8));
    fn_800F7B0C(state, self->_68);
    fn_800F7B0C(state, G(0x6CC));
    fn_800F7B0C(state, self->_B8);
    fn_800F7B0C(state, G(0x694));
    fn_800F7B0C(state, self->_BC);
    if (self->mode == 1) {
        fn_800F787C(state, G(0x6B4));
        fn_800F7B0C(state, H(0x724));
        fn_800F7B0C(state, H(0x720));
        fn_800F7B0C(state, H(0x71C));
    } else {
        fn_800F787C(state, G(0x6B0));
    }
    fn_8012B8F8(ctx->manager);
}

extern "C" void fn_80123228(Self* self, Context* ctx) {
    s32 count = self->_1C ? self->_1C->count : 0;
    for (s32 i = 0; i < count; i++)
        fn_80136080(ctx, self->_1C->data[i]);
}

extern "C" void fn_801232A4(Self* self, void* src) {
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
    Vec3 target;
    target.x = self->pos.x + self->dir.x;
    target.y = self->pos.y + self->dir.y;
    target.z = self->pos.z + self->dir.z;
    M44 view, proj;
    fn_800A7B64(&view, &self->pos, &target, &self->up);
    if (self->ortho) {
        fn_800A786C(&proj, self->_E0, self->_DC, self->_D8, self->_D4, self->nearZ, self->farZ);
    } else {
        f32 angle = 0.017453292f * (2.0f * self->fov);
        fn_800A7A00(&proj, angle, angle, 1.0f, self->nearZ, self->farZ);
    }
    CALLP(self->_5C, 0x74, &view);
    CALLP(self->_60, 0x74, &proj);

    void* tex = self->_64 + I32(lbl_8023973C, 8);
    fn_800A6E3C(tex, src);
    fn_800A67F4(tex, tex, &view);
    fn_800A67F4(tex, tex, &proj);
    M44 bias;
    fn_800A66FC(&bias);
    Vec3 offset;
    offset.x = 0.5f;
    offset.y = -0.5f;
    offset.z = 0.0f;
    fn_800A7088(&bias, &offset);
    Vec3 scale;
    scale.z = 0.0f;
    scale.x = scale.y = 0.5f;
    fn_800A6EE0(&bias, &scale);
    fn_800A67F4(tex, tex, &bias);

    /* Second matrix: view space, depth remapped to the ramp coordinates. */
    tex = self->_68 + I32(lbl_8023973C, 8);
    fn_800A6E3C(tex, src);
    fn_800A67F4(tex, tex, &view);
    f32 scaleT = lbl_801E7DD8[self->mode];
    f32 range = self->farZ - self->nearZ;
    M44 depth;
    fn_800A6E3C(&depth, &lbl_80239A30);
    depth.m[8] = self->farZ / range;
    depth.m[9] = depth.m[8] * scaleT;
    depth.m[11] = 1.0f;
    depth.m[15] = self->offset;
    depth.m[12] = self->farZ * (self->nearZ + self->offset) / range;
    depth.m[13] = depth.m[12] * scaleT;
    fn_800A67F4(tex, tex, &depth);
}

extern "C" void fn_801235A8() {
    fn_8005A488(lbl_80241A50, lbl_8023F720, 1);
    fn_8005A488(lbl_80241A54, lbl_8023F720, 1);

    void* metas[7] = {lbl_80240948, lbl_80240328, lbl_80240A58, lbl_8023F718,
                      lbl_8023F1F0, lbl_80241BE0, lbl_80241B88};
    for (s32 i = 0; i < 7; i++) {
        s32 count = fn_80056A68(metas[i]);
        for (s32 j = 0; j < count; j++)
            fn_801361E0(lbl_80241A50, fn_800569BC(metas[i], j), (void*)fn_801362B8);
    }

    Handler table[4] = {{lbl_80240A58, (void*)fn_801362B8}, {lbl_8023F718, (void*)fn_801362B8},
                        {lbl_8023F1F0, (void*)fn_801362B8}, {lbl_80240328, (void*)fn_801003E4}};
    for (s32 i = 0; i < 4; i++) {
        s32 count = fn_80056A68(table[i].meta);
        for (s32 j = 0; j < count; j++)
            fn_801361E0(lbl_80241A54, fn_800569BC(table[i].meta, j), table[i].fn);
    }
}

extern "C" void fn_801237F8(Self* self, const Vec4* color) {
    self->color.x = color->x;
    self->color.y = color->y;
    self->color.z = color->z;
    self->color.w = color->w;
    PTR(self->_BC, 0xC) = fn_800AE070(&self->color, 1);
    CALLP(self->_CC, 0x74, (void*)color);
}

extern "C" void fn_80123878(Self* self, Context* ctx) {
    if (!self->ready) {
        fn_801222F8();
        fn_80122920(self);
        fn_801235A8();
        self->ready = 1;
    }
    fn_801232A4(self, &ctx->_A4);

    void* saved = lbl_8023F720;
    lbl_8023F720 = lbl_80241A50;
    if (self->active) {
        void* state = ctx->state;
        fn_8012B7F0(ctx->manager, 0, 1);
        fn_800F7A50(state, self->_E4);
        fn_800F7A50(state, G(0x684));
        fn_800F7A50(state, G(0x690));
        fn_800F7A50(state, G(0x6E0));
        fn_800F7A50(state, G(0x708));
        fn_800F77D4(state, self->_5C);
        fn_800F77D4(state, self->_60);
        s32 count = self->_54->count;
        for (s32 i = 0; i < count; i++)
            fn_80136080(ctx, self->_54->data[i]);
        fn_800F787C(state, self->_60);
        fn_800F787C(state, self->_5C);
        fn_800F7B0C(state, G(0x708));
        fn_800F7B0C(state, G(0x6E0));
        fn_800F7B0C(state, G(0x690));
        fn_800F7B0C(state, G(0x684));
        fn_800F7A50(state, G(0x680));
        fn_80129668(ctx->manager, self->_A8, state);
        fn_800F7B0C(state, G(0x680));
        fn_80129668(ctx->manager, G(0x688), state);
        fn_800F7B0C(state, self->_E4);
        fn_8012B8F8(ctx->manager);
    }
    lbl_8023F720 = lbl_80241A54;
    fn_80122FAC(self, ctx);
    lbl_8023F720 = saved;
}

#pragma auto_inline reset
