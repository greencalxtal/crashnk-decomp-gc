// REL unit .text 0x280FF4..0x281F74 (from auto/tu_280ff4):
// fn_1_280FF4: cast the 12-float record at arg0 through fn_1_286F28 against
//   the 4-float direction at arg1; reject hits closer than 1e-5, return early
//   above arg1 (farg1), else normalise and fill the 0x40-byte hit record at
//   arg2 (normal, midpoint, near/far points).
// fn_1_281338: edge/vertex acceptance test for one triangle list entry
//   against a vertex set, with the flag byte at arg3 selecting the mode.
// fn_1_281954: the same test driven by an index list (arg5) instead of the
//   inline list walk.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Tri {
    u16 unk0, unk2, unk4;
};

struct List {
    u32 cap;
    u32 count;
    void** data;
};

struct Obj0 {
    f32 unk0, unk4, unk8;
    char pad[0x24];
    f32 unk30, unk34, unk38;
};

extern "C" {
f32 fn_1_286F28(f32* a, f32* b, f32* c, f32 d, f32 e, f32 f, f32 g, f32 h,
                f32 i, f32 j, f32 k, f32 l, f32 m, f32 n);
void fn_1_2F1D44(void* out, void* m, void* v, void* a, void* b, f32 c, f32 d,
                 f32 e, f32 f);
void fn_1_2F1DAC(void* out, void* m, void* v);
}

extern "C" f32 fn_1_280FF4(char* arg0, char* arg1, char* arg2, f32 farg0,
                           f32 farg1) {
    f32 m0[12];
    f32 v1[4];
    f32 out[12];
    f32 w;
    f32 t;
    f32 nx, ny, nz, len2, inv;
    f32 p0, p1, p2;
    s32 i;
    for (i = 0; i < 12; i++) {
        m0[i] = *(f32*)(arg0 + i * 4);
    }
    for (i = 0; i < 4; i++) {
        v1[i] = *(f32*)(arg1 + i * 4);
    }
    t = fn_1_286F28(v1, m0, out, m0[10], m0[9], m0[8], m0[7], m0[6], m0[5],
                    m0[4], m0[3], m0[2], m0[1], m0[0]) -
        farg0;
    if (t < 0.00001f) {
        return -1.0f;
    }
    if (t > farg1) {
        return t;
    }
    nx = *(f32*)(arg1 + 0) - out[0];
    ny = *(f32*)(arg1 + 4) - out[1];
    nz = *(f32*)(arg1 + 8) - out[2];
    len2 = (nz * nz) + ((nx * nx) + (ny * ny));
    if (len2 > 0.0f) {
        inv = 1.0f / sqrtf(len2);
        nx *= inv;
        ny *= inv;
        nz *= inv;
    }
    *(f32*)(arg2 + 0x44) = t;
    p0 = *(f32*)(arg1 + 0) - farg0 * nx;
    p1 = *(f32*)(arg1 + 4) - farg0 * ny;
    p2 = *(f32*)(arg1 + 8) - farg0 * nz;
    *(f32*)(arg2 + 0) = nx;
    *(f32*)(arg2 + 4) = ny;
    *(f32*)(arg2 + 8) = nz;
    *(f32*)(arg2 + 0xC) = w;
    *(f32*)(arg2 + 0x10) = 0.5f * (p0 + out[0]);
    *(f32*)(arg2 + 0x14) = 0.5f * (p1 + out[1]);
    *(f32*)(arg2 + 0x18) = 0.5f * (p2 + out[2]);
    *(f32*)(arg2 + 0x1C) = w;
    *(f32*)(arg2 + 0x20) = p0;
    *(f32*)(arg2 + 0x24) = p1;
    *(f32*)(arg2 + 0x28) = p2;
    *(f32*)(arg2 + 0x2C) = *(f32*)(arg1 + 0xC);
    *(f32*)(arg2 + 0x30) = out[0];
    *(f32*)(arg2 + 0x34) = out[1];
    *(f32*)(arg2 + 0x38) = out[2];
    *(f32*)(arg2 + 0x3C) = out[3];
    return t;
}

extern "C" s32 fn_1_281338(void* arg0_, void* arg1_, void* arg2_, u8* arg3,
                           void* arg4_, void* arg5) {
    Obj0* arg0 = (Obj0*)arg0_;
    u16* arg1 = (u16*)arg1_;
    char* arg2 = (char*)arg2_;
    List* arg4 = (List*)arg4_;
    char* arg5m = (char*)arg5;
    u8 temp_r3;
    s32 temp_r0;
    u16 temp_r30;
    Tri* temp_r28;
    void** var_r31;
    void** temp_r29;
    f32 t0, t1;
    f32 f5, f6, f7;
    f32 a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10;

    temp_r3 = *arg3;
    temp_r0 = (s32)(signed char)temp_r3 & 3;
    if (temp_r0 == 2) {
        return 1;
    }
    if (temp_r0 == 0) {
        var_r31 = (void**)arg4->data;
        temp_r30 = *(u16*)((char*)arg1 + (((u32)(signed char)temp_r3 >> 1) & 6));
        temp_r29 = (void**)((char*)arg4->data + arg4->count * 4);
        while (var_r31 != temp_r29) {
            temp_r28 = (Tri*)*var_r31;
            t0 = temp_r28->unk0;
            if (arg1_ != temp_r28 &&
                ((temp_r30 == temp_r28->unk0) || (temp_r30 == temp_r28->unk2) ||
                 (temp_r30 == temp_r28->unk4))) {
                if (temp_r30 == temp_r28->unk0) {
                    Vec4* v7 = (Vec4*)(arg2 + ((temp_r28->unk0 * 0x10) & 0xFFFF0));
                    Vec4* v6 = (Vec4*)(arg2 + ((temp_r28->unk2 * 0x10) & 0xFFFF0));
                    f32 f3 = v6->y;
                    f32 f4 = v6->z - v7->z;
                    f32 f1 = v6->x;
                    f32 f2 = f3 - v7->y;
                    a0 = f1 - v7->x;
                    a1 = f2;
                    a2 = f4;
                    fn_1_2F1D44(&a3, arg5m, &a0, v6, v7, f1, f2, f3, f4);
                    v7 = (Vec4*)(arg2 + ((temp_r28->unk0 * 0x10) & 0xFFFF0));
                    v6 = (Vec4*)(arg2 + ((temp_r28->unk4 * 0x10) & 0xFFFF0));
                    f3 = v6->y;
                    f4 = v6->z - v7->z;
                    f1 = v6->x;
                    f2 = f3 - v7->y;
                    a4 = f1 - v7->x;
                    a5 = f2;
                    a6 = f4;
                    fn_1_2F1D44(&a7, arg5m, &a4, v6, v7, f1, f2, f3, f4);
                    f5 = arg0->unk4;
                    f6 = arg0->unk0;
                    f7 = arg0->unk8;
                    if ((((f7 * a6) + ((f6 * a3) + (f5 * a4))) > 0.00001f) ||
                        (((f7 * a10) + ((f6 * a7) + (f5 * a8))) > 0.00001f)) {
                        return 0;
                    }
                }
                t1 = temp_r28->unk2;
                if (temp_r30 == t1) {
                    Vec4* v6 = (Vec4*)(arg2 + (((u16)t1 * 0x10) & 0xFFFF0));
                    Vec4* v5 = (Vec4*)(arg2 + ((temp_r28->unk0 * 0x10) & 0xFFFF0));
                    f32 f3 = v5->y;
                    f32 f4 = v5->z - v6->z;
                    f32 f1 = v5->x;
                    f32 f2 = f3 - v6->y;
                    a0 = f1 - v6->x;
                    a1 = f2;
                    a2 = f4;
                    fn_1_2F1D44(&a3, arg5m, &a0, v6, v5, f1, f2, f3, f4);
                    Vec4* v7 = (Vec4*)(arg2 + ((temp_r28->unk2 * 0x10) & 0xFFFF0));
                    Vec4* v6b = (Vec4*)(arg2 + ((temp_r28->unk4 * 0x10) & 0xFFFF0));
                    f3 = v6b->y;
                    f4 = v6b->z - v7->z;
                    f1 = v6b->x;
                    f2 = f3 - v7->y;
                    a4 = f1 - v7->x;
                    a5 = f2;
                    a6 = f4;
                    fn_1_2F1D44(&a7, arg5m, &a4, v6b, v7, f1, f2, f3, f4);
                    f5 = arg0->unk4;
                    f6 = arg0->unk0;
                    f7 = arg0->unk8;
                    if ((((f7 * a6) + ((f6 * a3) + (f5 * a4))) > 0.00001f) ||
                        (((f7 * a10) + ((f6 * a7) + (f5 * a8))) > 0.00001f)) {
                        return 0;
                    }
                }
                t1 = temp_r28->unk4;
                if (temp_r30 == t1) {
                    Vec4* v6 = (Vec4*)(arg2 + (((u16)t1 * 0x10) & 0xFFFF0));
                    Vec4* v5 = (Vec4*)(arg2 + ((temp_r28->unk2 * 0x10) & 0xFFFF0));
                    f32 f3 = v5->y;
                    f32 f4 = v5->z - v6->z;
                    f32 f1 = v5->x;
                    f32 f2 = f3 - v6->y;
                    a0 = f1 - v6->x;
                    a1 = f2;
                    a2 = f4;
                    fn_1_2F1D44(&a3, arg5m, &a0, v6, v5, f1, f2, f3, f4);
                    Vec4* v7 = (Vec4*)(arg2 + ((temp_r28->unk4 * 0x10) & 0xFFFF0));
                    Vec4* v6b = (Vec4*)(arg2 + ((temp_r28->unk0 * 0x10) & 0xFFFF0));
                    f3 = v6b->y;
                    f4 = v6b->z - v7->z;
                    f1 = v6b->x;
                    f2 = f3 - v7->y;
                    a4 = f1 - v7->x;
                    a5 = f2;
                    a6 = f4;
                    fn_1_2F1D44(&a7, arg5m, &a4, v6b, v7, f1, f2, f3, f4);
                    f5 = arg0->unk4;
                    f6 = arg0->unk0;
                    f7 = arg0->unk8;
                    if ((((f7 * a6) + ((f6 * a3) + (f5 * a4))) > 0.00001f) ||
                        (((f7 * a10) + ((f6 * a7) + (f5 * a8))) > 0.00001f)) {
                        return 0;
                    }
                }
            }
            var_r31++;
        }
    }
    temp_r3 = *arg3;
    if (((s32)(signed char)temp_r3 & 3) == 1) {
        u16 temp_r30_2 = *(u16*)((char*)arg1 +
                                ((((s32)(signed char)temp_r3 >> 2) & 3) * 2 & 0x1FE));
        u16 temp_r31 = *(u16*)((char*)arg1 + (((u32)(signed char)temp_r3 >> 3) & 6));
        void** var_r28 = (void**)arg4->data;
        void** temp_r29_2 = (void**)((char*)arg4->data + arg4->count * 4);
        while (var_r28 != temp_r29_2) {
            Tri* tri = (Tri*)*var_r28;
            u16 i0 = tri->unk0;
            if (arg1_ != tri &&
                ((temp_r30_2 == i0) || (temp_r30_2 == tri->unk2) ||
                 (temp_r30_2 == tri->unk4)) &&
                ((temp_r31 == i0) || (temp_r31 == tri->unk2) ||
                 (temp_r31 == tri->unk4))) {
                Vec4* v;
                if (temp_r30_2 != i0 && temp_r31 != i0) {
                    v = (Vec4*)(arg2 + ((i0 * 0x10) & 0xFFFF0));
                } else {
                    u16 i1 = tri->unk2;
                    if (temp_r30_2 != i1 && temp_r31 != i1) {
                        v = (Vec4*)(arg2 + ((i1 * 0x10) & 0xFFFF0));
                    } else {
                        v = (Vec4*)(arg2 + ((tri->unk4 * 0x10) & 0xFFFF0));
                    }
                }
                fn_1_2F1DAC(&a0, arg5m, v);
                if ((((a2 - arg0->unk38) * arg0->unk8) +
                     (((a0 - arg0->unk30) * arg0->unk0) +
                      ((a1 - arg0->unk34) * arg0->unk4))) > 0.00001f) {
                    return 0;
                }
            }
            var_r28++;
        }
    }
    return 1;
}
