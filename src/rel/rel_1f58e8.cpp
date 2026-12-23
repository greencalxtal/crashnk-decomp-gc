// REL .text 0x1F58E8..0x1F689C (VV rendering: a two-emitter particle effect).
// Class, member and callee names are placeholders; offsets and call targets
// are taken from the retail code.

#include "rel/vv_particle.h"

static inline void release(Rt* p) {
    if (p) {
        p->rc = p->rc - 1;
        if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

// Counted handle. adopt() takes over the reference a maker already holds.
struct Ptr {
    Rt* p;
    Ptr() { p = 0; }
    Ptr(const Ptr& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
    }
    void set(Rt* o) {
        if (o) o->rc = o->rc + 1;
        release(p);
        p = o;
    }
    Ptr& operator=(const Ptr& o) {
        set(o.p);
        return *this;
    }
    void adopt(Rt* o) {
        release(p);
        p = o;
    }
    ~Ptr() { release(p); }
};

#define FIELD(obj, type, off) (*(type*)((char*)(obj) + (off)))
#define SLOT(obj, off) (*(void***)(obj))[(off) / 4]
#define CALL0(obj, off) ((void (*)(void*))SLOT(obj, off))(obj)
#define CALL1(obj, off, type, a) ((void (*)(void*, type))SLOT(obj, off))(obj, a)

struct Emitter {
    u8 pad00[0x8C];
    float position[3];   // 0x8C
    float color[4];      // 0x98
    float start[4];      // 0xA8
    float end[4];        // 0xB8
    float size[2];       // 0xC8
    float speed[4];      // 0xD0
    float accel[2];      // 0xE0
    float scale[2];      // 0xE8
};

struct Params {
    void* parent;        // 0x00
    Rt* texture;         // 0x04
    const char* file;    // 0x08
    u8 additive;         // 0x0C
    u8 pad0D[7];
    float life;          // 0x14
    u8 pad18[4];
    float rate;          // 0x1C
    u8 pad20[4];
    s32 count;           // 0x24
    s32 perEmitter;      // 0x28
    u8 pad2C[0x50 - 0x2C];
    float sizeA;         // 0x50
    u8 pad54[8];
    s32 rows;            // 0x5C
    s32 columns;         // 0x60
    u8 pad64[0x80 - 0x64];
    float gravityB;      // 0x80
    float sizeB;         // 0x84
};

struct Effect {
    u8 pad00[0x24];
    u32 count;           // 0x24
    u8 pad28[4];
    Rt** items;          // 0x2C
    u8 pad30[4];
    void* buffer;        // 0x34
    u8 pad38[0x74 - 0x38];
    Rt* emitterA;        // 0x74
    u8 pad78[0x94 - 0x78];
    Rt* emitterB;        // 0x94
};

struct VertexConfig {
    Rt* format;          // 0x00
    s32 count;           // 0x04
    s32 unk08;
    float life;          // 0x0C
    float rate;          // 0x10
    float unk14;
    u8 unk18;
};

extern "C" {
extern const float lbl_1_rodata_17498;   // 0.0f
extern const float lbl_1_rodata_174A4;   // 1.0f
extern const float lbl_1_rodata_174BC;   // 0.0001f
extern const float lbl_1_rodata_174C0;   // 4.0f
extern const float lbl_1_rodata_174C4;   // 10.0f

void* fn_8005A8B4(void* self);           // memory pool of an object
void fn_8005A814(void* self, void* memory);
void fn_8005B9F8(void* list, void* item);
void fn_80112FA0(void* self);
void fn_80112E94(void* parent, void* child);
void fn_800CDFD8(void* particle);
void fn_80097578(void* texture, void* file, s32 index);
Rt* fn_800CC6E4(void* pool);
Rt* fn_80097A64(void* pool);
Rt* fn_800D48C4(void* pool);
Rt* fn_80111DA8(void* pool);
Rt* fn_1_1F291C(void* pool);
Rt* fn_1_1F2C1C(void* pool);
Rt* fn_800F5AD0(void* pool);
Rt* fn_80089F80(void* pool);
Rt* fn_80089144(void* pool);
Rt* fn_80098284(void* pool);
Rt* fn_8009ACD8(void* pool);
Rt* fn_8008CC54(void* pool);
Rt* fn_8008C8E0(void* pool);
Rt* fn_800924F0(void* pool);
Rt* fn_8008BA80(void* pool);
}

extern "C" void fn_1_1F58E8(Effect* self) {
    if (self->items) {
        for (u32 i = 0; i < self->count; i++) {
            Rt* item = self->items[i];
            item->rc = item->rc - 1;
            if ((item->rc & 0x7FFFFF) == 0) fn_800590E4(item);
        }
        fn_8005A814(self, self->items);
    }
    if (self->buffer) fn_8005A814(self, self->buffer);
    if (self->emitterA) {
        release(self->emitterA);
        self->emitterA = 0;
    }
    if (self->emitterB) {
        release(self->emitterB);
        self->emitterB = 0;
    }
    fn_80112FA0(self);
}

extern "C" void fn_1_1F59F8(Effect* self) {
    CALL0(self->emitterA, 0x8C);
    CALL0(self->emitterB, 0x8C);
}

// Runs fn_800CDFD8 over every particle of an emitter.
#define RESET_PARTICLES(member)                                                          \
    for (u32 i = 0; i < ((u32 (*)(void*))SLOT(self->member, 0x70))(self->member); i++) { \
        void* particle = ((void* (*)(void*, u32))SLOT(self->member, 0x5C))(self->member, i); \
        fn_800CDFD8(particle);                                                           \
        CALL1(self->member, 0x60, void*, particle);                                      \
    }

#define SET_EMITTER(e, z, sizeValue)                                  \
    float zero;                                                       \
    float one;                                                        \
    float life = params->life > lbl_1_rodata_174BC ? params->life     \
                                                   : lbl_1_rodata_174BC; \
    float step = lbl_1_rodata_174A4 / life;                           \
    zero = lbl_1_rodata_17498;                                        \
    one = lbl_1_rodata_174A4;                                         \
    e->position[0] = zero;                                            \
    e->position[1] = zero;                                            \
    e->position[2] = z;                                               \
    e->size[0] = sizeValue;                                           \
    e->size[1] = sizeValue;                                           \
    e->speed[0] = zero;                                               \
    e->speed[1] = zero;                                               \
    e->speed[2] = zero;                                               \
    e->speed[3] = zero;                                               \
    e->color[0] = one;                                                \
    e->color[1] = one;                                                \
    e->color[2] = one;                                                \
    e->color[3] = one;                                                \
    if (params->additive) {                                           \
        e->start[0] = -step;                                          \
        e->start[1] = -step;                                          \
        e->start[2] = -step;                                          \
        e->start[3] = zero;                                           \
    } else {                                                          \
        e->start[0] = zero;                                           \
        e->start[1] = zero;                                           \
        e->start[2] = zero;                                           \
        e->start[3] = -step;                                          \
    }                                                                 \
    e->end[0] = lbl_1_rodata_17498;                                   \
    e->end[1] = lbl_1_rodata_17498;                                   \
    e->end[2] = lbl_1_rodata_17498;                                   \
    e->end[3] = lbl_1_rodata_17498;                                   \
    e->accel[0] = lbl_1_rodata_17498;                                 \
    e->accel[1] = lbl_1_rodata_17498;                                 \
    e->scale[0] = lbl_1_rodata_174A4;                                 \
    e->scale[1] = lbl_1_rodata_174A4

extern "C" s32 fn_1_1F5A48(Effect* self, Params* params) {
    Emitter* e = (Emitter*)self->emitterA;
    RESET_PARTICLES(emitterA)
    SET_EMITTER(e, zero, params->sizeA);
    return 1;
}

extern "C" s32 fn_1_1F5BC8(Effect* self, Params* params) {
    Emitter* e = (Emitter*)self->emitterB;
    RESET_PARTICLES(emitterB)
    SET_EMITTER(e, -params->gravityB, params->sizeB);
    return 1;
}

extern "C" s32 fn_1_1F5D50(Effect* self, Params* params) {
    VertexConfig config;
    config.format = 0;
    config.count = 0;
    config.unk08 = 0;
    config.life = lbl_1_rodata_174C0;
    config.rate = lbl_1_rodata_174A4;
    config.unk14 = lbl_1_rodata_174C4;
    config.unk18 = 1;
    Ptr format;
    void* pool = fn_8005A8B4(self);
    release(self->emitterB);
    self->emitterB = fn_1_1F2C1C(pool);
    pool = fn_8005A8B4(self);
    release(self->emitterA);
    self->emitterA = fn_1_1F2C1C(pool);
    pool = fn_8005A8B4(self);
    format.adopt(fn_800D48C4(pool));
    FIELD(format.p, s32, 0x1C) = 0;
    FIELD(format.p, s32, 0x20) = 1;
    FIELD(format.p, s32, 0x08) = 3;
    FIELD(format.p, s32, 0x0C) = 2;
    FIELD(format.p, s32, 0x18) = 1;
    FIELD(format.p, s32, 0x10) = 1;
    FIELD(format.p, s32, 0x14) = 1;
    config.format = format.p;
    config.life = params->life;
    config.rate = params->rate;
    config.count = params->perEmitter * params->count;
    CALL1(self->emitterA, 0x90, VertexConfig*, &config);
    fn_1_1F5A48(self, params);
    config.count = params->count * (params->rows * params->columns);
    CALL1(self->emitterB, 0x90, VertexConfig*, &config);
    fn_1_1F5BC8(self, params);
    return 1;
}

// Loads the texture `name` through a new file object; null if either is missing.
extern "C" Ptr fn_1_1F5F68(void* pool, const char* name) {
    Ptr texture;
    if (name) {
        Ptr file;
        file.p = fn_800CC6E4(pool);
        if (((u8 (*)(void*, const char*))SLOT(file.p, 0x78))(file.p, name)) {
            texture.adopt(fn_80097A64(pool));
            FIELD(texture.p, s32, 0x3C) = 1;
            fn_80097578(texture.p, file.p, 0);
        }
    }
    return texture;
}

// Render state node shared by both emitters.
extern "C" Ptr fn_1_1F6098(Effect* self, Params* params) {
    Ptr node;
    node.p = fn_800F5AD0(fn_8005A8B4(self));
    Ptr state0;
    state0.p = fn_80089F80(fn_8005A8B4(self));
    Ptr blend;
    blend.p = fn_80089144(fn_8005A8B4(self));
    Ptr env;
    env.p = fn_80098284(fn_8005A8B4(self));
    Ptr texState;
    texState.p = fn_8009ACD8(fn_8005A8B4(self));
    Ptr state1;
    state1.p = fn_8008CC54(fn_8005A8B4(self));
    Ptr state2;
    state2.p = fn_8008C8E0(fn_8005A8B4(self));
    Ptr state3;
    state3.p = fn_800924F0(fn_8005A8B4(self));
    Ptr state4;
    state4.p = fn_8008BA80(fn_8005A8B4(self));
    Ptr texture;
    if (params->texture) {
        texture.set(params->texture);
    } else {
        texture = fn_1_1F5F68(fn_8005A8B4(self), params->file);
    }
    CALL1(state3.p, 0x74, s32, 0);
    CALL1(state0.p, 0x74, s32, 1);
    CALL1(texState.p, 0x58, s32, 0);
    CALL1(texState.p, 0x74, s32, texture.p != 0);
    CALL1(env.p, 0x58, s32, 0);
    CALL1(env.p, 0x78, Rt*, texture.p);
    CALL1(state1.p, 0x74, s32, 0);
    CALL1(state2.p, 0x74, s32, 1);
    if (params->additive) {
        CALL1(blend.p, 0x74, s32, 1);
        CALL1(blend.p, 0x78, s32, 1);
    } else {
        CALL1(blend.p, 0x74, s32, 4);
        CALL1(blend.p, 0x78, s32, 5);
    }
    CALL1(state4.p, 0x78, s32, 0);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), state0.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), env.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), texState.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), state1.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), state2.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), blend.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), state3.p);
    fn_8005B9F8(FIELD(node.p, void*, 0x20), state4.p);
    ((void (*)(void*, s32, s32))SLOT(node.p, 0x64))(node.p, 0x40, 1);
    return node;
}

// Attaches params->parent -> state node -> self -> group -> both emitters.
extern "C" s32 fn_1_1F65D8(Effect* self, Params* params) {
    Ptr state;
    Ptr geometryA;
    Ptr geometryB;
    Ptr group;
    state = fn_1_1F6098(self, params);
    void* pool = fn_8005A8B4(self);
    group.adopt(fn_80111DA8(pool));
    pool = fn_8005A8B4(self);
    geometryA.adopt(fn_1_1F291C(pool));
    pool = fn_8005A8B4(self);
    geometryB.adopt(fn_1_1F291C(pool));
    CALL1(geometryA.p, 0x7C, Rt*, self->emitterA);
    FIELD(geometryA.p, u8, 0x0C) = 1;
    CALL1(geometryB.p, 0x7C, Rt*, self->emitterB);
    FIELD(geometryB.p, u8, 0x0C) = 1;
    fn_8005B9F8(FIELD(group.p, void*, 0x20), geometryA.p);
    fn_8005B9F8(FIELD(group.p, void*, 0x20), geometryB.p);
    fn_80112E94(self, group.p);
    fn_80112E94(state.p, self);
    fn_80112E94(params->parent, state.p);
    return 1;
}
