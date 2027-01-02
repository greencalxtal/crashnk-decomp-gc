// REL unit .text 0x1DD184..0x1DDA18 (VV rendering: ripple geometry and scene node build).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_particle.h"

struct Vec3 {
    float x, y, z;
};
struct Vec2 {
    float x, y;
};
// vtable slots by retail byte offset; dXX are fillers.
struct Verts {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void setPos(s32 i, Vec3* p);
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void d90();
    virtual void d94();
    virtual void setColor(s32 i, u32 c);
    virtual void d9C();
    virtual void dA0();
    virtual void dA4();
    virtual void dA8();
    virtual void dAC();
    virtual void dB0();
    virtual void dB4();
    virtual void dB8();
    virtual void setUV(s32 set, s32 i, Vec2* uv);
};
// vtable slots by retail byte offset; dXX are fillers.
struct Buffer {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void create(u32* flags, s32 n, s32 a, s32 b);
    virtual void d78();
    virtual void d7C();
    virtual void d80();
    virtual void d84();
    virtual void d88();
    virtual void d8C();
    virtual void set90(s32 a, s32 b, s32 c);
};
// vtable slots by retail byte offset; dXX are fillers.
struct State74 {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void set(s32 v);
};
// vtable slots by retail byte offset; dXX are fillers.
struct State78 {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void set(s32 v);
};
// vtable slots by retail byte offset; dXX are fillers.
struct Blend {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void set58(s32 v);
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void set(bool on);
};
// vtable slots by retail byte offset; dXX are fillers.
struct Env {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void set58(s32 v);
    virtual void d5C();
    virtual void d60();
    virtual void d64();
    virtual void d68();
    virtual void d6C();
    virtual void d70();
    virtual void d74();
    virtual void set(void* sprite);
};
// vtable slots by retail byte offset; dXX are fillers.
struct NodeV {
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void d54();
    virtual void d58();
    virtual void d5C();
    virtual void d60();
    virtual void set64(s32 a, s32 b);
};
struct Geom {
    u8 pad00[0x0C];
    Verts* verts;    // 0x0C
};
struct Owner {
    u8 pad00[0x3C];
    s32 count;    // 0x3C, quads
};
// The refcounted object the makers return; only +0x20 is used.
struct Node : Rt {
    u8 pad08[0x20 - 8];
    void* f20;
};
struct NodeRef {
    Node* p;
    ~NodeRef() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};
struct Config {
    u8 pad00[0x24];
    u32 mask;     // 0x24, which switches are set
    u32 value;    // 0x28, their values
};

extern "C" {
extern const float lbl_1_rodata_17318;    // 0.0f
extern const float lbl_1_rodata_1731C;    // 1.0f
extern void* lbl_1_bss_54DE0;
void fn_1_1E933C(Geom* geom, s32 n);
void* fn_8005A8B4(void* self);
Node* fn_80111DA8(void* pool);
Rt* fn_1_1E8B78(void* pool);
Node* fn_800F5AD0(void* pool);
Rt* fn_80089F80(void* pool);
Rt* fn_800924F0(void* pool);
Rt* fn_8008BA80(void* pool);
Rt* fn_8009ACD8(void* pool);
Rt* fn_8008CC54(void* pool);
Rt* fn_80098284(void* pool);
Rt* fn_8008A778(void* pool);
void fn_8005B9F8(void* list, void* item);
}

#define VERTEX(i, u, v)                                                                      \
    uv.x = u;                                                                                \
    uv.y = v;                                                                                \
    geom->verts->setPos(i, &pos);             \
    geom->verts->setColor(i, 0xFFFFFF00);         \
    geom->verts->setUV(0, i, &uv)

// Fills `n` vertices (six per quad): positions at the origin, white colour,
// unit quad texture coordinates.
extern "C" void fn_1_1DD184(Geom* geom, s32 n) {
    float one = lbl_1_rodata_1731C;
    float zero = lbl_1_rodata_17318;
    Vec3 pos;
    Vec2 uv;
    pos.z = zero;
    pos.y = zero;
    pos.x = zero;
    uv.y = zero;
    uv.x = zero;
    for (s32 i = 0; i < n; i += 6) {
        s32 j;
        VERTEX(i, zero, zero);
        j = i + 1;
        VERTEX(j, one, zero);
        j = i + 2;
        VERTEX(j, one, one);
        j = i + 3;
        VERTEX(j, one, one);
        j = i + 4;
        VERTEX(j, zero, one);
        j = i + 5;
        VERTEX(j, zero, zero);
    }
    fn_1_1E933C(geom, -1);
}

// Builds the ripple geometry under a new node. r5 is not read. The geometry is
// handed out through `out` without its own reference.
extern "C" Ref fn_1_1DD470(Owner* self, s32 unused, Rt** out) {
    NodeRef node;
    node.p = fn_80111DA8(fn_8005A8B4(self));
    RefT geom;
    u32 flags = 0;
    geom.p = 0;
    void* pool;
    s32 n;
    n = self->count * 6;
    pool = fn_8005A8B4(self);
    if (geom.p) {
        geom.p->rc = geom.p->rc - 1;
        if ((geom.p->rc & 0x7FFFFF) == 0) fn_800590E4(geom.p);
    }
    geom.p = fn_1_1E8B78(pool);
    flags |= 1;
    flags &= ~2u;
    flags |= 4;
    flags &= ~0xF0000u;
    flags |= 0x10000;
    ((Buffer*)geom.p)->create(&flags, n, 2, 0);
    ((Buffer*)geom.p)->set90(3, 0, 0);
    fn_8005B9F8(node.p->f20, geom.p);
    fn_1_1DD184((Geom*)geom.p, n);
    *out = geom.p;
    return *(Ref*)&node;
}

// Builds the render state node: each switch in `cfg` defaults to on unless the
// mask selects it and the value says otherwise.
extern "C" Ref fn_1_1DD610(void* self, Config* cfg) {
    NodeRef node;
    node.p = fn_800F5AD0(fn_8005A8B4(self));
    if (!(cfg->mask & 0x20) || (s32)((cfg->value >> 5) & 1) != 1) {
        RefT x;
        x.p = fn_80089F80(fn_8005A8B4(self));
        ((State74*)x.p)->set(1);
        fn_8005B9F8(node.p->f20, x.p);
    }
    if (!(cfg->mask & 2) || ((cfg->value >> 1) & 1)) {
        RefT x;
        x.p = fn_800924F0(fn_8005A8B4(self));
        ((State74*)x.p)->set(0);
        fn_8005B9F8(node.p->f20, x.p);
    }
    if (!(cfg->mask & 0x10) || ((cfg->value >> 4) & 1)) {
        RefT x;
        x.p = fn_8008BA80(fn_8005A8B4(self));
        ((State78*)x.p)->set(0);
        fn_8005B9F8(node.p->f20, x.p);
    }
    if (!(cfg->mask & 1) || (s32)(cfg->value & 1) != 1 || lbl_1_bss_54DE0 == 0) {
        RefT x;
        x.p = fn_8009ACD8(fn_8005A8B4(self));
        ((Blend*)x.p)->set58(0);
        ((Blend*)x.p)->set(lbl_1_bss_54DE0 != 0);
        fn_8005B9F8(node.p->f20, x.p);
    }
    if (!(cfg->mask & 4) || ((cfg->value >> 2) & 1)) {
        RefT x;
        x.p = fn_8008CC54(fn_8005A8B4(self));
        ((State74*)x.p)->set(0);
        fn_8005B9F8(node.p->f20, x.p);
    }
    RefT tex;
    tex.p = fn_80098284(fn_8005A8B4(self));
    ((Env*)tex.p)->set58(0);
    ((Env*)tex.p)->set(lbl_1_bss_54DE0);
    fn_8005B9F8(node.p->f20, tex.p);
    RefT last;
    last.p = fn_8008A778(fn_8005A8B4(self));
    ((State74*)last.p)->set(1);
    fn_8005B9F8(node.p->f20, last.p);
    ((NodeV*)node.p)->set64(0x40, 1);
    return *(Ref*)&node;
}
