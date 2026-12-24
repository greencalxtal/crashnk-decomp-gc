// REL unit .text 0x112544..0x11337C (cold census, HUD speedometer/minimap/loading):
// the widget setup, per-frame transform update and the timer block of one HUD
// element. The callee set and every field offset was read from the retail
// disassembly; the transform math of fn_1_11259C is written out with the
// same operand order as retail.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_11259C: same calls, field offsets and float expressions; mwcc keeps
//   the matrix temporaries on the stack in another order.
// - the remaining functions are short and written with the same operation
//   order; the byte differences are scheduling and register choice.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VT(p) (*(void***)(p))

// engine globals (the value of the global is the pointer)
extern "C" void* lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_5FCA4;
extern "C" void* lbl_802408D8;
extern "C" char lbl_1_data_16870[];
extern "C" char lbl_1_data_16894[];
extern "C" char lbl_1_data_168A0[];
extern "C" char lbl_1_data_168B0[];
extern "C" f32 lbl_1_rodata_15FA8;
extern "C" f32 lbl_1_rodata_15FB8;
extern "C" f32 lbl_1_rodata_15FD8;
extern "C" f32 lbl_1_rodata_15FEC;

extern "C" void* fn_1_4EDC8(void*, s32);
extern "C" void fn_1_105C0(void**, void*);
extern "C" void fn_1_59DE8(void*, void*);
extern "C" void fn_1_110B20(void*, s32);
extern "C" void fn_1_103814(void*);
extern "C" s32 fn_1_103380(void*, s32, s32);
extern "C" s32 fn_1_1031B8(void*, char*, f32*, s32, s32, f32, f32);
extern "C" s32 fn_1_232BAC(void*, void*, void*, s32, s32);
extern "C" void* fn_1_6C4B4(void*);
extern "C" void fn_1_6C43C(void*, s32);
extern "C" void fn_1_22978C();
extern "C" void* fn_8011CE90(void*, void*, void*);
extern "C" void fn_8011318C(void*, void*);
extern "C" void fn_80112E94(void*, void*);
extern "C" u8 fn_8005A5AC(void*, void*);
extern "C" void fn_800590E4(void*);
extern "C" void fn_800A66FC(void*);
extern "C" void fn_800A6E3C(void*, void*);
extern "C" void fn_800A6EE0(void*, void*);
extern "C" void fn_800A6EFC(void*, void*);
extern "C" void fn_800A72A0(void*, f32, f32, f32);
extern "C" void fn_800A211C(void*, void*);
extern "C" void fn_800A82D4(void*, void*, void*);
extern "C" int sscanf(const char*, const char*, ...);

extern "C" void fn_1_112FA8(void*);

static u8* frame() {
    return *(u8**)((u8*)lbl_1_bss_84C0 + 4);
}
static s32 frame_ticks() {
    return *(s32*)(frame() + 0xC);
}

// dst = normalize(src); src is read before dst is written (dst may alias src)
static void normalise3(const f32* src, f32* dst) {
    f32 x = src[0], y = src[1], z = src[2];
    f32 l2 = x * x + y * y + z * z;
    f32 len = (l2 > lbl_1_rodata_15FA8) ? sqrtf(l2) : l2;
    f32 inv = lbl_1_rodata_15FB8 / len;
    dst[0] = x * inv;
    dst[1] = y * inv;
    dst[2] = z * inv;
}

// state 3/5 timer start: the anim object r gets a zero start and a tick rate,
// self gets the end tick
static void start_anim(void* self, void* r) {
    U8(self, 0xA4) = 1;
    F32(r, 0x44) = lbl_1_rodata_15FA8;
    F32(r, 0x48) = (f32)frame_ticks() / lbl_1_rodata_15FD8;
    S32(self, 0xA8) = frame_ticks() + S32(self, 0x48);
}

// refresh widget Z: copy the translation of its child matrix into the
// transform block, then hand the block to fn_800A211C
static void sync_widget(void* Z) {
    u8* W = (u8*)PTR(Z, 0);
    f32 t[3];
    fn_800A6EFC(W + 0x64, t);
    u8* Y2 = (u8*)PTR(W, 0x10C);
    F32(Y2, 8) = t[0];
    F32(Y2, 0xC) = t[1];
    F32(Y2, 0x10) = t[2];
    F32(Y2, 0x14) = F32(W, 0x114);
    fn_800A211C(PTR(W, 0x110), PTR(W, 0x10C));
}

extern "C" void fn_1_112544(void* self, s32 a, u8 b) {
    U8(self, 0xD4) = b;
    S32(self, 0x5C) = a;
    S32(self, 0x68) = 0;
    fn_1_110B20(self, 1);
    fn_1_103814(lbl_1_bss_43CDC);
    S32(self, 4) = 1;
}

extern "C" void fn_1_11259C(void* self) {
    if (PTR(self, 0xC) == 0 || PTR(self, 0x10) == 0) {
        return;
    }
    void* holder = fn_1_4EDC8(lbl_1_bss_12C5C, 0);
    if (holder != 0) {
        f32 M[16];
        fn_800A66FC(M);
        fn_1_59DE8(holder, M);
        f32 T[16];
        fn_800A6E3C(T, M);
        f32 V[3];
        fn_800A6EFC(M, V);

        // rows 0, 2, 1 of M, normalised (retail order)
        f32 R0[3], R1[3], R2[3];
        normalise3(M + 0, R0);
        normalise3(M + 8, R2);
        normalise3(M + 4, R1);

        // culling probe: A = V + R2, B = V + K * R2
        f32 K = lbl_1_rodata_15FEC;
        f32 A[3], B[3];
        for (s32 i = 0; i < 3; i++) {
            A[i] = V[i] + R2[i];
            B[i] = R2[i] * K + V[i];
        }
        void* obj = PTR(lbl_1_bss_60E68, 0x74);
        if ((u8)fn_1_232BAC(obj, A, B, 0, 0)) {
            V[0] = F32(obj, 0x30);
            V[1] = F32(obj, 0x34);
            V[2] = F32(obj, 0x38);
        }

        // new translation = V + s*R0 + s2*R1 + s3*R2
        f32 s = F32(self, 0x14);
        f32 s2 = F32(self, 0x18);
        f32 s3 = F32(self, 0x1C);
        f32 Tr[3];
        for (s32 i = 0; i < 3; i++) {
            f32 p = V[i] + R0[i] * s;
            f32 q = R1[i] * s2;
            f32 r = R2[i] * s3;
            Tr[i] = (p + q) + r;
        }
        fn_800A6EE0(T, Tr);
        ((void (*)(void*, void*))VT(PTR(self, 8))[0x88 / 4])(PTR(self, 8), T);

        f32* yf = (f32*)fn_1_6C4B4(PTR(self, 0x10));
        for (s32 i = 0; i < 16; i++) {
            yf[i] = T[i];
        }
        sync_widget(PTR(self, 0x10));

        if (F32(self, 0x28) != lbl_1_rodata_15FA8) {
            F32(self, 0x28) = lbl_1_rodata_15FA8;
        }

        void* out = 0;
        fn_1_105C0(&out, lbl_1_bss_4604);
        void* r30 = out;
        if (r30 == 0 || fn_8005A5AC(r30, lbl_802408D8) == 0) {
            r30 = 0;
        }
        if (out != 0) {
            s32* rc = (s32*)((u8*)out + 4);
            *rc = *rc - 1;
            if ((*rc & 0x7FFFFF) == 0) {
                fn_800590E4(out);
            }
        }
        if (r30 != 0) {
            fn_80112E94(r30, PTR(self, 8));
            fn_1_6C43C(PTR(self, 0x10), 0);
        }
    }

    void* X = PTR(self, 8);
    if (X != 0) {
        if (lbl_1_bss_5FCA4 == 0 || (S32(lbl_1_bss_5FCA4, 0x24) & 4) == 0) {
            fn_1_22978C();
        }
        void* r = fn_8011CE90(X, lbl_1_data_16870, lbl_1_bss_5FCA4);
        if (r != 0) {
            start_anim(self, r);
        }
    }

    fn_1_112FA8(self);
    if (PTR(self, 0x10) != 0) {
        f32 t[3];
        fn_800A6EFC(fn_1_6C4B4(PTR(self, 0x10)), t);
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_16894, t, 0, 0, lbl_1_rodata_15FA8,
                    lbl_1_rodata_15FB8);
    }
}

extern "C" void fn_1_112E50(void* self) {
    void* X = PTR(self, 8);
    if (X != 0) {
        if (lbl_1_bss_5FCA4 == 0 || (S32(lbl_1_bss_5FCA4, 0x24) & 4) == 0) {
            fn_1_22978C();
        }
        void* r = fn_8011CE90(X, lbl_1_data_16870, lbl_1_bss_5FCA4);
        if (r != 0) {
            start_anim(self, r);
        }
    }

    fn_1_112FA8(self);
    if (PTR(self, 0x10) != 0) {
        f32 t[3];
        fn_800A6EFC(fn_1_6C4B4(PTR(self, 0x10)), t);
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_168A0, t, 0, 0, lbl_1_rodata_15FA8,
                    lbl_1_rodata_15FB8);
        fn_1_103814(lbl_1_bss_43CDC);
    }
}

extern "C" void fn_1_112FA8(void* self) {
    S32(self, 0xAC) = S32(self, 0x4C) + frame_ticks();
    U8(self, 0xA5) = 1;
    if (S32(self, 4) == 3) {
        void* Y = fn_1_6C4B4(PTR(self, 0xC));
        f32 z = F32(self, 0x58) - F32(self, 0x54) * (f32)S32(self, 0x4C);
        fn_800A72A0(Y, lbl_1_rodata_15FA8, lbl_1_rodata_15FA8, z);
        sync_widget(PTR(self, 0xC));
    }
}

extern "C" void fn_1_113090(void* self) {
    U8(self, 0xA5) = 0;
    if (S32(self, 4) == 3) {
        void* Y = fn_1_6C4B4(PTR(self, 0xC));
        fn_800A72A0(Y, lbl_1_rodata_15FA8, lbl_1_rodata_15FA8, F32(self, 0x58));
        sync_widget(PTR(self, 0xC));
    }
}

extern "C" void fn_1_11312C(void* self) {
    if (PTR(self, 0xC) == 0 || PTR(self, 0x10) == 0) {
        return;
    }
    if (((s32(*)(void*))VT(PTR(self, 8))[0x50 / 4])(PTR(self, 8)) == 0) {
        return;
    }
    while (((s32(*)(void*))VT(PTR(self, 8))[0x50 / 4])(PTR(self, 8)) > 0) {
        void* X = PTR(self, 8);
        void* r30 = ((void* (*)(void*, s32))VT(X)[0x54 / 4])(X, 0);
        if (r30 == 0 || fn_8005A5AC(r30, lbl_802408D8) == 0) {
            r30 = 0;
        }
        fn_8011318C(r30, X);
        fn_1_6C43C(PTR(self, 0x10), 1);
    }
}

extern "C" void fn_1_113214(void* self) {
    S32(self, 0x334) = 0;
    S32(self, 0xA0) = 0;
    S32(self, 0x68) = fn_1_103380(lbl_1_bss_43CDC, S32(self, 0x60), S32(self, 0x5C) + 0x25);
}

extern "C" s32 fn_1_113268(const char* str, f32* out) {
    f32 a, b, c;
    if (sscanf(str, lbl_1_data_168B0, &a, &b, &c) != 3) {
        return 0;
    }
    out[0] = a;
    out[1] = b;
    out[2] = c;
    return 1;
}

extern "C" void fn_1_1132D8(void* unused, void* a, void* outA, void* outB) {
    // buf[k] sits at sp+8+4k: buf[0] is the 4x4 result, buf[1..16] the identity
    // matrix at sp+0xC (the two overlap in retail too)
    f32 buf[18];
    fn_800A66FC(&buf[1]);
    fn_800A82D4(&buf[0], &buf[1], a);
    f32* oa = (f32*)outA;
    f32* ob = (f32*)outB;
    oa[0] = buf[13];
    oa[1] = buf[14];
    oa[2] = buf[15];
    ob[0] = -buf[9];
    ob[1] = -buf[10];
    ob[2] = -buf[11];
}
