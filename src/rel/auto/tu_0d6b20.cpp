// main_rel unit .text 0xD6B20-0xD78AC
//
// Weapons/items draw helpers. fn_1_D6B20 walks a list of items (stride 0x20),
// builds a quaternion from each item's axis and angle, converts it to a
// matrix and dispatches per item type. fn_1_D754C walks a pointer list and
// does the same for its own item kind, then calls through a vtable.
//
// Equivalent, not matching: the retail code is a stack-frame dataflow with
// spills and reloads, so the C keeps a byte-addressed frame (fr) and the same
// frame offsets as the asm. Control flow is the retail flow. Uninitialised
// stack reads are reproduced as zero: fn_1_D6B20 reads fr+0x10c (only feeds
// fr+0x1ec, which fn_1_D6A74 never reads) and fn_1_D754C reads fr+0x6c into
// f29 before the loop (it becomes the w of the quaternion at fr+0xbc).
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern void* lbl_1_bss_4A1E8;
extern void* lbl_1_bss_4A204;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_49FCC;
extern void* lbl_1_bss_49FD8;
extern void* lbl_1_bss_967C;
extern u8 lbl_1_bss_365F8[];
extern f32 lbl_1_rodata_156E8;
extern f32 lbl_1_rodata_156F0;
extern f32 lbl_1_rodata_156F4;
extern f32 lbl_1_rodata_156F8;
extern f32 lbl_1_rodata_15710;

extern "C" {
s32 fn_1_196CF0(u32 a, s32 b, s32 c);
u8 fn_8005A5AC(void* obj, void* meta);
void* fn_1_136A10(void* a, s32 b);
void fn_800A66FC(void* p);
void fn_800AAF98(const void* q, void* m);
void fn_800AAAA8(void* q, const void* m);
void fn_800AD76C(void* v, void* b);
void fn_1_D6A74(float* out, const float* in);
s32 fn_1_232BAC(void* a, void* b, void* c, s32 d, s32 e);
void* fn_1_D7ACC(void* unused, void* a, void* b, int c, int d);
void* fn_1_D7A2C(void* unused, void* a, void* b, int c, int d);
void fn_1_2D6E8(void* a, void* b);
void* fn_1_DF474(void* self, void* a2, void* a3, void* a4, void* str);
double cos(double x);
double sin(double x);
}

#define FRF(o) (*(float*)(fr + (o)))
#define OBJF(p, o) (*(float*)((u8*)(p) + (o)))
#define OBJS(p, o) (*(s32*)((u8*)(p) + (o)))
#define OBJP(p, o) (*(void**)((u8*)(p) + (o)))
#define OBJU8(p, o) (*(u8*)((u8*)(p) + (o)))

// Lookup gated by a meta object: fn_1_196CF0 then fn_8005A5AC on the result.
static void* gate(void* arg, void* meta) {
    void* r = (void*)fn_1_196CF0((u32)arg, (s32)meta, 0);
    if (r != 0 && fn_8005A5AC(r, meta) != 0) {
        return r;
    }
    return 0;
}

extern "C" void fn_1_D6B20(void* a0, void* a1) {
    u8 fr[0x2b0] = {0};
    u8* G = lbl_1_bss_365F8;
    void* A = gate(a1, lbl_1_bss_4A1E8);
    void* B = gate(a1, lbl_1_bss_4A204);
    if (A == 0) {
        return;
    }
    fn_1_136A10(OBJP(lbl_1_bss_730, 0x54), 1);
    void* Y74 = OBJP(lbl_1_bss_60E68, 0x74);
    fn_800A66FC(fr + 0x1f0);

    for (s32 i = 0; i < OBJS(OBJP(A, 8), 8); i++) {
        s32 po = i * 4;     // byte offset into the flag table
        s32 pi = i * 0x20;  // byte offset into the item array
        u8* it = (u8*)OBJP(OBJP(A, 8), 0x10) + pi;
        s32 ty = OBJS(it, 0);
        void* Z = lbl_1_bss_27C0;

        u8 r5 = !(ty == 3 || ty == 4 || ty == 5 || ty == 7 || ty == 8);
        s32 s54 = OBJS(Z, 0x54);
        if (s54 == 1) {
            r5 = 0;
        } else if (s54 == 4) {
            r5 = r5 || (ty == 7 || ty == 8);
        } else if (s54 == 0) {
            s32 s58 = OBJS(Z, 0x58);
            if (s58 == 6) {
                r5 = (ty == 3 || ty == 4 || ty == 5);
            } else if (s58 == 5) {
                r5 = r5 || (ty == 7 || ty == 8);
            }
        }
        if (r5 == 0) {
            continue;
        }

        u32 fw = *(u32*)((u8*)OBJP(OBJP(B, 8), 0x10) + po);
        s32 s58 = OBJS(Z, 0x58);
        if ((fw & 2) && s54 == 4 && s58 == 0xf && OBJU8(Z, 0x84) == 0) {
            continue;
        }
        if ((fw & 4) && s54 == 4 && s58 == 0xf && OBJU8(Z, 0x84) != 0) {
            continue;
        }

        // Item quaternion: angle = K1 * item[0x1c]; axis = item[0x10..0x18].
        float K1 = lbl_1_rodata_156E8;
        float ang = K1 * OBJF(it, 0x1c);
        FRF(0x104) = OBJF(it, 0x14);
        FRF(0x100) = OBJF(it, 0x10);
        FRF(0x108) = OBJF(it, 0x18);
        float fc = (float)cos((double)ang);
        float f30 = FRF(0x100);
        float f31 = FRF(0x104);
        float f28 = FRF(0x108);
        float f27 = FRF(0x10c);  // retail reads this uninitialised slot
        float fs = (float)sin((double)ang);
        float K4 = lbl_1_rodata_156F4;
        FRF(0x1d0) = fc;
        FRF(0x1e0) = f30 * fs;
        FRF(0x1e4) = f31 * fs;
        FRF(0x1e8) = f28 * fs;
        FRF(0x1ec) = f27;
        FRF(0x170) = OBJF(it, 0x4);
        FRF(0x174) = OBJF(it, 0x8);
        FRF(0x178) = OBJF(it, 0xc);
        FRF(0x17c) = K4;
        fn_1_D6A74((float*)(fr + 0xe0), (const float*)(fr + 0x1d0));
        fn_800AAF98(fr + 0xe0, fr + 0x1f0);

        if ((s8)G[0x3b8] == 0) {
            *(s32*)(G + 0x3b4) = 0;
            G[0x3b8] = 1;
        }
        if ((s8)G[0x3c0] == 0) {
            *(s32*)(G + 0x3bc) = 1;
            G[0x3c0] = 1;
        }
        if ((s8)G[0x3c8] == 0) {
            *(s32*)(G + 0x3c4) = 2;
            G[0x3c8] = 1;
        }
        s32 ia = *(s32*)(G + 0x3b4);
        s32 ib = *(s32*)(G + 0x3bc);
        s32 ic = *(s32*)(G + 0x3c4);

        // Rows a/b/c of the 4x4 matrix at fr+0x1f0, copied to 0x18c/0x180/0x198.
        FRF(0x18c) = FRF(0x1f0 + ia * 16);
        FRF(0x190) = FRF(0x1f4 + ia * 16);
        FRF(0x194) = FRF(0x1f8 + ia * 16);
        FRF(0x180) = FRF(0x1f0 + ib * 16);
        FRF(0x184) = FRF(0x1f4 + ib * 16);
        FRF(0x188) = FRF(0x1f8 + ib * 16);
        FRF(0x198) = FRF(0x1f0 + ic * 16);
        FRF(0x19c) = FRF(0x1f4 + ic * 16);
        FRF(0x1a0) = FRF(0x1f8 + ic * 16);

        u8 flag = (B == 0) ? 1 : (u8)(fw & 1);
        if (flag == 0) {
            goto after_block;
        }

        {
            float K8 = lbl_1_rodata_156F8;
            float c0 = FRF(0x198);
            float c1 = FRF(0x19c);
            float c2 = FRF(0x1a0);
            float d0 = c0 * K8;
            float d1 = c1 * K8;
            float d2 = c2 * K8;
            FRF(0x160) = d0 + FRF(0x170);
            FRF(0x164) = d1 + FRF(0x174);
            FRF(0x168) = d2 + FRF(0x178);
            s32 ok = fn_1_232BAC(Y74, fr + 0x170, fr + 0x160, 0, 0);
            if ((u8)ok == 0) {
                goto after_block;
            }
        }

        // Matrix sub-block: pos = Y[0x30..0x3c], dir = Y[0x40..0x48].
        FRF(0x170) = OBJF(Y74, 0x30);
        FRF(0x174) = OBJF(Y74, 0x34);
        FRF(0x178) = OBJF(Y74, 0x38);
        FRF(0x17c) = OBJF(Y74, 0x3c);
        {
            float v0 = OBJF(Y74, 0x40);
            float v1 = OBJF(Y74, 0x44);
            float v2 = OBJF(Y74, 0x48);
            FRF(0x198) = v0;
            FRF(0x19c) = v1;
            FRF(0x1a0) = v2;
            FRF(0x14c) = v0;
            FRF(0x150) = v1;
            FRF(0x154) = v2;
        }
        fn_800AD76C(fr + 0x14c, fr + 0x180);
        {
            float x = FRF(0x14c);
            float y = FRF(0x150);
            float z = FRF(0x154);
            float sq = z * z + (x * x + y * y);
            float len = sq;
            if (sq > lbl_1_rodata_156F0) {
                len = sqrtf(sq);
            }
            float inv = K4 / len;
            FRF(0x140) = FRF(0x198);
            FRF(0x144) = FRF(0x19c);
            FRF(0x148) = FRF(0x1a0);
            FRF(0x14c) = x * inv;
            FRF(0x150) = y * inv;
            FRF(0x154) = z * inv;
        }
        fn_800AD76C(fr + 0x140, fr + 0x14c);
        {
            float x2 = FRF(0x140);
            float y2 = FRF(0x144);
            float z2 = FRF(0x148);
            float sq2 = z2 * z2 + (x2 * x2 + y2 * y2);
            float len2 = sq2;
            if (sq2 > lbl_1_rodata_156F0) {
                len2 = sqrtf(sq2);
            }
            float inv2 = K4 / len2;
            float n0 = x2 * inv2;
            float n1 = y2 * inv2;
            float n2 = z2 * inv2;
            FRF(0x140) = n0;
            FRF(0x144) = n1;
            FRF(0x148) = n2;

            // Matrix rows: a = normalised first vector, c = raw Y, b = normalised second.
            FRF(0x1f0 + ia * 16) = FRF(0x14c);
            FRF(0x1f4 + ia * 16) = FRF(0x150);
            FRF(0x1f8 + ia * 16) = FRF(0x154);
            FRF(0x1f0 + ic * 16) = FRF(0x198);
            FRF(0x1f4 + ic * 16) = FRF(0x19c);
            FRF(0x1f8 + ic * 16) = FRF(0x1a0);
            FRF(0x1f0 + ib * 16) = n0;
            FRF(0x1f4 + ib * 16) = n1;
            FRF(0x1f8 + ib * 16) = n2;
        }
        fn_800AAAA8(fr + 0x130, fr + 0x1f0);
        {
            float w = FRF(0x13c);
            FRF(0x1d0) = -w;
            FRF(0x1e0) = FRF(0x130);
            FRF(0x1e4) = FRF(0x134);
            FRF(0x1e8) = FRF(0x138);
            FRF(0x1ec) = K4;
        }

    after_block:
        {
            s32 ty2 = OBJS(it, 0);
            if (ty2 == 7 || ty2 == 8) {
                float K3 = lbl_1_rodata_15710;
                float s0 = FRF(0x198) * K3;
                float s1 = FRF(0x19c) * K3;
                float s2 = FRF(0x1a0) * K3;
                FRF(0x170) = FRF(0x170) + s0;
                FRF(0x174) = FRF(0x174) + s1;
                FRF(0x178) = FRF(0x178) + s2;
                if (ty2 == 7) {
                    fn_1_D7ACC(a0, fr + 0x170, fr + 0x1d0, 0, 0);
                } else {
                    fn_1_D7A2C(a0, fr + 0x170, fr + 0x1d0, 0, 0);
                }
            }
        }
    }
}

extern "C" void fn_1_D754C(void* unused, void* a1) {
    u8 fr[0x100] = {0};
    void* R29 = lbl_1_bss_967C;
    void* Ag = gate(a1, lbl_1_bss_49FCC);
    if (Ag == 0) {
        return;
    }
    void* R28 = fn_1_136A10(OBJP(lbl_1_bss_730, 0x54), 1);
    fn_800A66FC(fr + 0xc0);
    float K1 = lbl_1_rodata_156E8;
    float K4 = lbl_1_rodata_156F4;
    float K3 = lbl_1_rodata_15710;
    float f29 = FRF(0x6c);  // retail reads this uninitialised slot once, before the loop

    for (s32 r27 = 0; r27 < OBJS(OBJP(Ag, 8), 8); r27++) {
        s32 r26 = r27 * 4;
        void* r25 = *(void**)((u8*)OBJP(OBJP(Ag, 8), 0x10) + r26);
        if (r25 != 0 && fn_8005A5AC(r25, lbl_1_bss_49FD8) == 0) {
            r25 = 0;
        }

        float ang = K1 * OBJF(r25, 0x24);
        FRF(0x64) = OBJF(r25, 0x1c);
        FRF(0x60) = OBJF(r25, 0x18);
        FRF(0x68) = OBJF(r25, 0x20);
        float fc = (float)cos((double)ang);
        float f27 = FRF(0x60);
        float f26 = FRF(0x64);
        float fs = (float)sin((double)ang);
        float f25 = FRF(0x68);
        FRF(0xa0) = fc;
        FRF(0xbc) = f29;
        FRF(0xb0) = f27 * fs;
        FRF(0xb4) = f26 * fs;
        FRF(0xb8) = f25 * fs;
        FRF(0x80) = OBJF(r25, 0xc);
        FRF(0x84) = OBJF(r25, 0x10);
        FRF(0x88) = OBJF(r25, 0x14);
        FRF(0x8c) = K4;
        fn_1_D6A74((float*)(fr + 0x40), (const float*)(fr + 0xa0));
        fn_800AAF98(fr + 0x40, fr + 0xc0);

        if (OBJS(r25, 8) != 0) {
            continue;
        }
        float m02 = FRF(0xc8);
        float m12 = FRF(0xd8);
        float m22 = FRF(0xe8);
        FRF(0x80) = FRF(0x80) + m02 * K3;
        FRF(0x84) = FRF(0x84) + m12 * K3;
        FRF(0x88) = FRF(0x88) + m22 * K3;

        void* R25b = OBJP(r25, 0x28);
        void* fp = *(void**)((u8*)*(void**)R28 + 0x1c);
        s32 vr = ((s32(*)(void*, s32))fp)(R28, 0xf0);
        void* r4v = 0;
        if (vr != 0) {
            r4v = fn_1_DF474((void*)(s32)vr, R28, fr + 0x80, fr + 0xa0, R25b);
        }
        fn_1_2D6E8(R29, r4v);
    }
}
