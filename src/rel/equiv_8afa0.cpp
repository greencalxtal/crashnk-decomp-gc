// REL unit .text 0x8AFA0..0x8BC78 (card 375, Kart physics): the player kart
// object (vtable lbl_1_data_FA90): constructor, member-array init callback,
// deleting destructor, the respawn/teleport placement (fn_1_8B334), the
// orientation/basis setters (fn_1_8B78C/8B7D0/8B920/8B9C8) and the push-out
// move along the controller direction (fn_1_8BB00).
//
// EQUIVALENT, not matching: mwcc schedules the vector temporaries differently
// and retail's 16-byte stack realignment prologue (stwux) for the aligned
// locals is not reproduced.
//
// Every field offset and call below was read from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_08afa0.s). Float arguments that retail
// leaves in stale registers (fn_1_232BAC, fn_1_290890, fn_1_979EC) are not
// passed.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
extern f32 lbl_1_bss_68C50[4];
extern u8 lbl_1_bss_68B90[];
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_22108;
extern f32 lbl_1_rodata_14AD0;  // 0.0f
extern f32 lbl_1_rodata_14AD4;  // -1.0f
extern f32 lbl_1_rodata_14AD8;  // 1000.0f
extern f32 lbl_1_rodata_14ADC;  // -20.0f
extern f32 lbl_1_rodata_14AE0;  // 5000.0f
extern f32 lbl_1_rodata_14AF8;  // 1.0f
extern f32 lbl_1_rodata_14AFC;  // 0.001f
extern u8 lbl_1_data_FA48[];    // "PlayerKart"
extern u8 lbl_1_data_FA90[];    // vtable

void fn_1_2350BC(void*, s32);
void fn_80007024(void*, void (*)(void*), s32, s32, s32);
void fn_1_979EC(void*);
void fn_1_91E44(void*);
s32 fn_1_231B68(void*, void*, void*, void*, f32, f32);
void fn_1_235274(void*, s32, s32);
void fn_1_234B0C(void*);
u32* fn_1_97CE0(void*, void*);
void fn_1_2921D8(void*, s32);
void fn_1_2319B8(void*, void*);
void fn_1_231B3C(void*, void*);
void fn_1_23534C(void*, s32);
void fn_1_230F80(void*, s32);
void fn_1_235120(void*, s32);
void fn_1_236F64(void*, void*, s32);
void fn_1_37C78(void*, void*);
u8 fn_1_232BAC(void*, void*, void*, s32, s32);
void fn_1_290890(void*);
void fn_1_293394(void*);
void fn_1_290C98(void*, void*, f32);
void fn_1_2396A0(void*, void*, s32);
void fn_1_28FF3C(void*, void*);
void fn_1_8C68C(void*, s32, s32);
void fn_1_8C9C8(void*, s32, s32);
void fn_1_9297C(void*);
void fn_1_93360(void*);
void fn_1_91EB4(void*);
void fn_1_91F90(void*, s32);
void fn_1_2F2114(void*, void*);
void fn_1_2F1D44(void*, void*, void*);
void fn_1_9F090(void*, void*, void*);

void fn_1_8B284(void*);
void fn_1_8B78C(void*, void*);
void fn_1_8B7D0(void*);
void fn_1_8B920(void*, void*);
void fn_1_8B9C8(void*);

// Constructor: (this, unused, s32 id, u8 flagA, u8 flagB)
void* fn_1_8AFA0(void* self, void* unused, s32 id, u8 flagA, u8 flagB) {
    s32 kind = 6;
    if (!flagB) {
        kind = flagA ? 8 : 7;
    }
    fn_1_2350BC(self, kind);
    PTR(self, 0) = lbl_1_data_FA90;
    fn_80007024((u8*)self + 0x1E4, fn_1_8B284, 0, 12, 12);
    F32(self, 0x4C4) = lbl_1_rodata_14AD0;
    F32(self, 0x4C8) = lbl_1_rodata_14AD4;
    F32(self, 0x4CC) = lbl_1_rodata_14AD0;
    fn_1_979EC((u8*)self + 0x3A0);
    S32(self, 0x38) = 0;
    S32(self, 0x3C) = 0;
    S32(self, 0x3A0) = id;
    U8(self, 0x3A4) = flagA;
    fn_1_91E44(self);

    f32 pos[3];
    pos[0] = lbl_1_rodata_14AD0;
    pos[1] = lbl_1_rodata_14AD0;
    pos[2] = lbl_1_rodata_14AD0;
    S32(self, 0x40) = fn_1_231B68(lbl_1_bss_60E68, lbl_1_data_FA48, pos,
                                  (u8*)self + 0x60, F32(self, 0x5C), lbl_1_rodata_14AD8);
    fn_1_235274(self, S32(self, 0x40), 0);
    fn_1_234B0C(self);
    U8(self, 0x28) = 1;

    // Remove every body of the kart object from the world's body list
    // (swap-with-last erase).
    void* world = PTR(lbl_1_bss_60E68, 0x74);
    void* phys = PTR(PTR(PTR(self, 0x2C), 0), 0x94);
    for (s32 i = 0; i < S32(phys, 0x28C); i++) {
        void* body = ((void**)PTR(phys, 0x290))[i];
        s32 count = S32(world, 0x20);
        s32 idx = 0;
        for (; idx < count; idx++) {
            if (((void**)PTR(world, 0x1C))[idx] == body) {
                break;
            }
        }
        if (idx == count) {
            idx = -1;
        }
        if (idx >= 0 && idx < count) {
            void* key = world ? (u8*)world + 8 : 0;
            void** it = (void**)PTR(body, 0x10);
            while ((u8*)it < (u8*)PTR(body, 0x10) + S32(body, 0xC) * 8) {
                if (*it == key) {
                    it = (void**)fn_1_97CE0((u8*)body + 8, it);
                } else {
                    it += 2;
                }
            }
            s32 last = S32(world, 0x20) - 1;
            S32(world, 0x20) = last;
            ((void**)PTR(world, 0x1C))[idx] = ((void**)PTR(world, 0x1C))[last];
        }
    }
    S32(self, 0x464) = -1;
    S32(self, 0x468) = -1;
    S32(self, 0x46C) = -1;
    void* obj = PTR(PTR(self, 0x2C), 0);
    if (flagB) {
        fn_1_2921D8(PTR(obj, 0x94), 0x80);
    } else if (flagA) {
        fn_1_2921D8(PTR(obj, 0x94), 0x200);
        fn_1_2319B8(lbl_1_bss_60E68, PTR(PTR(self, 0x2C), 0));
    } else {
        fn_1_2921D8(PTR(obj, 0x94), 0x100);
        fn_1_2319B8(lbl_1_bss_60E68, PTR(PTR(self, 0x2C), 0));
    }
    return self;
}

// Callback for the member array at +0x1E4: resets one 12-byte element.
void fn_1_8B284(void* p) {
    F32(p, 0) = lbl_1_rodata_14AD0;
    F32(p, 4) = lbl_1_rodata_14AD4;
    F32(p, 8) = lbl_1_rodata_14AD0;
}

// Deleting destructor.
void* fn_1_8B2A4(void* self, s16 flags) {
    if (self) {
        PTR(self, 0) = lbl_1_data_FA90;
        fn_1_23534C(self, 0);
        fn_1_230F80(lbl_1_bss_60E68, S32(self, 0x40));
        S32(self, 0x40) = 0;
        fn_1_235120(self, 0);
        if (flags > 0) {
            fn_1_236F64(self, PTR(self, 4), 0x11);
        }
    }
    return self;
}

static void copyBody(void* b) {
    F32(b, 0x150) = F32(b, 0x30);
    F32(b, 0x154) = F32(b, 0x34);
    F32(b, 0x158) = F32(b, 0x38);
    F32(b, 0x15C) = F32(b, 0x3C);
    F32(b, 0x104) = F32(b, 0x30);
    F32(b, 0x108) = F32(b, 0x34);
    F32(b, 0x10C) = F32(b, 0x38);
}

// Place the kart at position `pos` (vec4) with transform `xf` (+0x10 basis).
void fn_1_8B334(void* self, f32* pos, f32* xf) {
    void* world = lbl_1_bss_60E68;
    void* probe = PTR(world, 0x74);
    fn_1_2319B8(world, PTR(PTR(self, 0x2C), 0));
    fn_1_231B3C(lbl_1_bss_60E68, PTR(PTR(self, 0x2C), 0));

    f32 m[8];  // +0x00 vec4, +0x10 vec4 (as retail's stack copy of xf)
    m[0] = xf[0];
    m[4] = xf[4];
    m[5] = xf[5];
    m[6] = xf[6];
    m[7] = xf[7];
    fn_1_8B920(PTR(PTR(self, 0x2C), 0), m);

    f32 q[4];
    q[0] = lbl_1_bss_68C50[0];
    q[1] = lbl_1_bss_68C50[1];
    q[2] = lbl_1_bss_68C50[2];
    q[3] = lbl_1_bss_68C50[3];
    fn_1_37C78(PTR(PTR(self, 0x2C), 0), q);
    q[0] = lbl_1_bss_68C50[0];
    q[1] = lbl_1_bss_68C50[1];
    q[2] = lbl_1_bss_68C50[2];
    q[3] = lbl_1_bss_68C50[3];
    fn_1_8B78C(PTR(PTR(self, 0x2C), 0), q);

    void* kobj = PTR(PTR(self, 0x2C), 0);
    f32 dx = F32(kobj, 0x20);
    f32 dy = F32(kobj, 0x24);
    f32 dz = F32(kobj, 0x28);
    f32 dw = F32(kobj, 0x2C);
    f32 back = lbl_1_rodata_14ADC;  // -20.0f
    f32 reach = F32(self, 0x5C) + F32(lbl_1_bss_60E68, 0x50);

    f32 from[4], to[4];
    from[0] = dx * back + pos[0];
    from[1] = dy * back + pos[1];
    from[2] = dz * back + pos[2];
    from[3] = dw;
    to[0] = dx * reach + pos[0];
    to[1] = dy * reach + pos[1];
    to[2] = dz * reach + pos[2];
    to[3] = dw;

    s32 grounded;
    if (fn_1_232BAC(probe, to, from, 0, 0)) {
        void* k = PTR(PTR(self, 0x2C), 0);
        f32 r = F32(self, 0x5C) + F32(lbl_1_bss_60E68, 0x50);
        void* body = PTR(k, 0x94);
        F32(body, 0x30) = F32(k, 0x20) * r + F32(probe, 0x30);
        F32(body, 0x34) = F32(k, 0x24) * r + F32(probe, 0x34);
        F32(body, 0x38) = F32(k, 0x28) * r + F32(probe, 0x38);
        F32(body, 0x3C) = F32(k, 0x2C);
        copyBody(body);
        fn_1_290890(body);
        fn_1_293394(body);
        s32 surf = S32(probe, 0x54);
        grounded = (surf >= 0x18 && surf <= 0x1A) ? 1 : 0;
    } else {
        void* body = PTR(PTR(PTR(self, 0x2C), 0), 0x94);
        F32(body, 0x30) = pos[0];
        F32(body, 0x34) = pos[1];
        F32(body, 0x38) = pos[2];
        F32(body, 0x3C) = pos[3];
        copyBody(body);
        fn_1_290890(body);
        fn_1_293394(body);
        grounded = 1;
    }
    void* body = PTR(PTR(PTR(self, 0x2C), 0), 0x94);
    F32(body, 0x1B8) = lbl_1_rodata_14AD0;
    F32(PTR(PTR(PTR(self, 0x2C), 0), 0x94), 0x1B4) = lbl_1_rodata_14AD0;
    fn_1_290C98(PTR(PTR(PTR(self, 0x2C), 0), 0x94), body, lbl_1_rodata_14AE0);

    u8 buf[0x30];
    fn_1_2396A0(buf, lbl_1_bss_68B90, 0x30);
    fn_1_28FF3C(PTR(PTR(PTR(self, 0x2C), 0), 0x94), buf);
    void* b2 = PTR(PTR(PTR(self, 0x2C), 0), 0x94);
    // virtual call, vtable slot at +0x1C: (this, 1, 1)
    typedef void (*Fn)(void*, s32, s32);
    (*(Fn*)((u8*)PTR(b2, 0) + 0x1C))(b2, 1, 1);
    S32(self, 0x3E0) = 0;
    fn_1_8C68C(self, 1, 0);
    fn_1_9297C(self);
    fn_1_93360(self);
    fn_1_979EC((u8*)self + 0x3A0);
    fn_1_91EB4(self);
    fn_1_91F90(self, grounded);
}

// Store the orientation quaternion (vec4) into the physics body (+0x70) and
// refresh the cached axis/length.
void fn_1_8B78C(void* obj, void* q) {
    void* body = PTR(obj, 0x94);
    F32(body, 0x70) = F32(q, 0);
    F32(body, 0x74) = F32(q, 4);
    F32(body, 0x78) = F32(q, 8);
    F32(body, 0x7C) = F32(q, 12);
    fn_1_8B7D0(obj);
}

// Copy the vector at +0x70 from the body at +0x94 into +0x70/+0x80 and
// normalise +0x80 (length kept at +0x90).
void fn_1_8B7D0(void* o) {
    void* body = PTR(o, 0x94);
    F32(o, 0x70) = F32(body, 0x70);
    F32(o, 0x74) = F32(body, 0x74);
    F32(o, 0x78) = F32(body, 0x78);
    F32(o, 0x7C) = F32(body, 0x7C);
    F32(o, 0x80) = F32(o, 0x70);
    F32(o, 0x84) = F32(o, 0x74);
    F32(o, 0x88) = F32(o, 0x78);
    F32(o, 0x8C) = F32(o, 0x7C);
    // separate statements: retail does not fuse these multiply-adds
    f32 xx = F32(o, 0x80) * F32(o, 0x80);
    f32 yy = F32(o, 0x84) * F32(o, 0x84);
    f32 zz = F32(o, 0x88) * F32(o, 0x88);
    f32 len = xx + yy;
    len = zz + len;
    if (len > lbl_1_rodata_14AD0) {
        len = sqrtf(len);
    }
    if (len != lbl_1_rodata_14AD0) {
        f32 inv = lbl_1_rodata_14AF8 / len;
        F32(o, 0x80) = F32(o, 0x80) * inv;
        F32(o, 0x84) = F32(o, 0x84) * inv;
        F32(o, 0x88) = F32(o, 0x88) * inv;
    }
    F32(o, 0x90) = len;
    if (F32(o, 0x90) <= lbl_1_rodata_14AFC) {
        F32(o, 0x80) = lbl_1_rodata_14AD0;
        F32(o, 0x84) = lbl_1_rodata_14AD0;
        F32(o, 0x88) = lbl_1_rodata_14AD0;
        // retail stores f0 (a stale register) at +0x8C; the +0x70 copy's w
        // is the closest defined value.
        F32(o, 0x8C) = F32(o, 0x7C);
    }
}

// Set the body's matrix (+0x40, +0x50..+0x5C) from `m`, rebuild the
// transform at +0xE0 and refresh the object basis vectors.
void fn_1_8B920(void* obj, void* m) {
    void* b = PTR(obj, 0x94);
    F32(b, 0x40) = F32(m, 0x00);
    F32(b, 0x50) = F32(m, 0x10);
    F32(b, 0x54) = F32(m, 0x14);
    F32(b, 0x58) = F32(m, 0x18);
    F32(b, 0x5C) = F32(m, 0x1C);
    fn_1_2F2114((u8*)b + 0xE0, (u8*)b + 0x40);
    F32(b, 0x160) = F32(b, 0x40);
    F32(b, 0x170) = F32(b, 0x50);
    F32(b, 0x174) = F32(b, 0x54);
    F32(b, 0x178) = F32(b, 0x58);
    F32(b, 0x17C) = F32(b, 0x5C);
    fn_1_290890(b);
    fn_1_293394(b);
    fn_1_8B9C8(obj);
}

// Object basis vectors: transform the unit Y, Z and X axes by the body
// transform at +0xE0 and store them at +0x10, +0x20, +0x30.
void fn_1_8B9C8(void* obj) {
    f32 in[4], out[4];
    in[0] = lbl_1_rodata_14AD0;
    in[1] = lbl_1_rodata_14AF8;
    in[2] = lbl_1_rodata_14AD0;
    fn_1_2F1D44(out, (u8*)PTR(obj, 0x94) + 0xE0, in);
    F32(obj, 0x10) = out[0];
    F32(obj, 0x14) = out[1];
    F32(obj, 0x18) = out[2];
    F32(obj, 0x1C) = out[3];
    in[0] = lbl_1_rodata_14AD0;
    in[1] = lbl_1_rodata_14AD0;
    in[2] = lbl_1_rodata_14AF8;
    fn_1_2F1D44(out, (u8*)PTR(obj, 0x94) + 0xE0, in);
    F32(obj, 0x20) = out[0];
    F32(obj, 0x24) = out[1];
    F32(obj, 0x28) = out[2];
    F32(obj, 0x2C) = out[3];
    in[0] = lbl_1_rodata_14AF8;
    in[1] = lbl_1_rodata_14AD0;
    in[2] = lbl_1_rodata_14AD0;
    fn_1_2F1D44(out, (u8*)PTR(obj, 0x94) + 0xE0, in);
    F32(obj, 0x30) = out[0];
    F32(obj, 0x34) = out[1];
    F32(obj, 0x38) = out[2];
    F32(obj, 0x3C) = out[3];
}

// Push the kart body along its forward axis by `scale` (+0x380) and notify.
void fn_1_8BB00(void* self) {
    if (!PTR(self, 0x38)) {
        return;
    }
    f32 a[4], b[4];
    fn_1_9F090(lbl_1_bss_22108, a, b);
    void* c = PTR(self, 0x38);
    typedef void (*Fn)(void*, void*, void*);
    (*(Fn*)((u8*)PTR(c, 4) + 0x28))(c, a, b);

    void* k = PTR(PTR(self, 0x2C), 0);
    f32 s = F32(self, 0x380);
    a[0] = F32(k, 0x20);
    a[1] = F32(k, 0x24);
    a[2] = F32(k, 0x28);
    a[3] = F32(k, 0x2C);
    a[0] *= s;
    a[1] *= s;
    a[2] *= s;
    void* body0 = PTR(k, 0x94);
    a[0] += F32(body0, 0x30);
    a[1] += F32(body0, 0x34);
    a[2] += F32(body0, 0x38);
    void* body = PTR(k, 0x94);
    F32(body, 0x30) = a[0];
    F32(body, 0x34) = a[1];
    F32(body, 0x38) = a[2];
    F32(body, 0x3C) = a[3];
    copyBody(body);
    fn_1_290890(body);
    fn_1_293394(body);
    fn_1_8C9C8(self, 0xD, 0);
}
}
