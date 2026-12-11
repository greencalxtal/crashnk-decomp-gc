// Engine unit .text 0x800ABFE8..0x800ACE64: collision-shape callback
// registration plus the sphere/box/plane overlap tests it registers.
// Reconstructed from the retail disassembly (m2c draft cleaned up); every
// call's arguments were traced in the asm (m2c drops the register argument
// that was set long before the call). The retail code is paired-single in
// places; this is the scalar equivalent.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU32 u32;
typedef igS32 s32;
typedef igU8 u8;

struct M44 {
    f32 m[16];
};

struct Flagged {
    u8 _00[0x24];
    u32 flags;   // 0x24
};

extern "C" {
extern void* lbl_80239928;
extern void* lbl_80239A88;
extern void* lbl_80239AB0;

void fn_800A2394();
void fn_800AA850();
void fn_800A156C(f32* self, f32* out);
void fn_800AD8E4(f32* out, f32* a, f32* m);

// Broad-phase registration helpers.
void fn_800B0BFC(void* h, void* key, void* value);
void fn_800B0C5C(void* h, void* key, void* value);
void fn_800B0CBC(void* h, void* key, void* value);
void fn_800B0D1C(void* h, void* cb, void** out);
void fn_800B0D58(void* h, void* cb, void** out);
void fn_800B0D94(void* h, void* cb, void** out);
void fn_800B0DD0(void* h, void* cb, void** out);
void fn_800B0E0C(void* h, void* cb, void** out);
void fn_800B0E48(void* h, void* cb, void** out);
void fn_800B0E84(void* h, void* cb, void** out);
void fn_800B0EC0(void* h, void* cb, void** out);
void fn_800B0EFC(void* h, void* cb, void** out);
s32 fn_800B0F38(void* self, void* arg);
s32 fn_800B0F94(void* a, void* b);
s32 fn_800B1010(void* self, void* arg);
void fn_800B10E8(void* self, void* arg);
void fn_800B1144(void* self, char* base, s32 count);

// Collision callbacks registered below (defined later in this file).
s32 fn_800AC35C(M44* a, M44* b);
s32 fn_800AC3F0(M44* a, M44* b);
s32 fn_800AC450(M44* a, M44* b);
s32 fn_800AC4CC(M44* a, M44* b);
s32 fn_800AC618(M44* a, M44* b);
s32 fn_800AC66C(M44* a, M44* b);
s32 fn_800AC770(M44* a, M44* b);
s32 fn_800AC814(M44* a, M44* b);
s32 fn_800AC904(M44* a, M44* b);
void fn_800AC978(M44* a, M44* b);
void fn_800ACAAC(M44* a, M44* b);
void fn_800ACC84(void* a, M44* b);
void fn_800ACD00(M44* a, M44* b);
// Registered from other units.
void fn_800ACE64();
void fn_800ACE84();
void fn_800ACE94();
void fn_800ACEB0();
}

static inline f32 sqrt_approx(f32 x) {
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    v.u = 0x1FBD1DF5 + (v.u >> 1);
    f32 y = v.f;
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    return y;
}

// Registers every collision callback on the three broad-phase objects.
extern "C" void fn_800ABFE8(void) {
    void* temp_r31;
    void* temp_r31_2;

    temp_r31 = lbl_80239AB0;
    if (((void*) lbl_80239928 == 0) || !(((Flagged*) lbl_80239928)->flags & 4)) {
        fn_800A2394();
    }
    fn_800B0BFC(temp_r31, lbl_80239928, (void*) fn_800AC35C);
    temp_r31_2 = lbl_80239AB0;
    if (((void*) lbl_80239A88 == 0) || !(((Flagged*) lbl_80239A88)->flags & 4)) {
        fn_800AA850();
    }
    fn_800B0BFC(temp_r31_2, lbl_80239A88, (void*) fn_800AC3F0);
    fn_800B0BFC(lbl_80239AB0, lbl_80239AB0, (void*) fn_800AC450);
    fn_800B0CBC(lbl_80239AB0, lbl_80239928, (void*) fn_800AC66C);
    fn_800B0CBC(lbl_80239AB0, lbl_80239A88, (void*) fn_800AC618);
    fn_800B0CBC(lbl_80239AB0, lbl_80239AB0, (void*) fn_800AC770);
    fn_800B0C5C(lbl_80239AB0, lbl_80239928, (void*) fn_800AC978);
    fn_800B0C5C(lbl_80239AB0, lbl_80239AB0, (void*) fn_800ACAAC);
    fn_800B0D1C(lbl_80239AB0, (void*) fn_800AC4CC, &lbl_80239AB0);
    fn_800B0D94(lbl_80239AB0, (void*) fn_800AC814, &lbl_80239AB0);
    fn_800B0D58(lbl_80239AB0, (void*) fn_800ACC84, &lbl_80239AB0);
    fn_800B0E0C(lbl_80239AB0, (void*) fn_800AC904, &lbl_80239AB0);
    fn_800B0DD0(lbl_80239AB0, (void*) fn_800ACD00, &lbl_80239AB0);
    fn_800B0E48(lbl_80239AB0, (void*) fn_800ACE64, &lbl_80239AB0);
    fn_800B0E84(lbl_80239AB0, (void*) fn_800ACE84, &lbl_80239AB0);
    fn_800B0EC0(lbl_80239AB0, (void*) fn_800ACE94, &lbl_80239AB0);
    fn_800B0EFC(lbl_80239AB0, (void*) fn_800ACEB0, &lbl_80239AB0);
}

// Sphere radius scaled into the matrix and through the transform.
extern "C" void fn_800AC22C(M44* arg0, M44* arg1) {
    f32 temp_f0_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f1;
    f32 var_f4;

    if (!(arg0->m[5] < 0.0f)) {
        temp_f0 = arg1->m[1];
        temp_f3 = arg1->m[5];
        temp_f2 = arg1->m[0];
        temp_f5 = arg1->m[9];
        temp_f4 = arg1->m[4];
        temp_f3_2 = arg1->m[2];
        temp_f4_2 = arg1->m[6];
        temp_f5_2 = arg1->m[8];
        temp_f3_3 = (temp_f3_2 * temp_f3_2) + ((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        temp_f2_2 = arg1->m[10];
        temp_f1 = (temp_f4_2 * temp_f4_2) + ((temp_f4 * temp_f4) + (temp_f3 * temp_f3));
        temp_f0_2 = (temp_f2_2 * temp_f2_2) + ((temp_f5_2 * temp_f5_2) + (temp_f5 * temp_f5));
        if ((temp_f3_3 > temp_f1) && (temp_f3_3 > temp_f0_2)) {
            var_f4 = temp_f3_3;
        } else if (temp_f1 > temp_f0_2) {
            var_f4 = temp_f1;
        } else {
            var_f4 = temp_f0_2;
        }
        if (var_f4 > 0.0f) {
            var_f1 = sqrt_approx(var_f4);
        } else {
            var_f1 = var_f4;
        }
        arg0->m[5] = arg0->m[5] * var_f1;
        fn_800AD8E4(&arg0->m[2], &arg0->m[2], arg1->m);
    }
}

// Sphere vs axis-aligned box, squared-distance form.
extern "C" s32 fn_800AC35C(M44* arg0, M44* arg1) {
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f3;
    s32 var_ctr;
    s32 var_r5;
    f32* temp_r6;

    if ((arg1->m[2] > arg1->m[5]) || (arg0->m[5] < 0.0f)) {
        return 0;
    }
    temp_f2 = arg0->m[5];
    var_f3 = 0.0f;
    var_r5 = 0;
    var_ctr = 3;
    do {
        temp_r6 = (f32*) ((char*) arg1 + var_r5);
        temp_f1 = *(f32*) ((char*) arg0 + var_r5 + 8);
        if (temp_f1 < temp_r6[2]) {
            var_f3 += (temp_f1 - temp_r6[2]) * (temp_f1 - temp_r6[2]);
        } else if (temp_f1 > temp_r6[5]) {
            var_f3 += (temp_f1 - temp_r6[5]) * (temp_f1 - temp_r6[5]);
        }
        var_r5 += 4;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return temp_f2 * temp_f2 >= var_f3;
}

// Sphere vs plane: distance from the sphere centre to the plane.
extern "C" s32 fn_800AC3F0(M44* arg0, M44* arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;

    temp_f4 = arg0->m[5];
    temp_f5 = 0.0f;
    if (temp_f4 < temp_f5) {
        return 0;
    }
    temp_f0 = arg0->m[3] * arg1->m[3];
    temp_f2 = arg0->m[2];
    temp_f1 = arg1->m[2];
    temp_f4 = temp_f4 + arg1->m[5];
    temp_f3 = arg0->m[4];
    temp_f0 = temp_f2 * temp_f1 + temp_f0;
    temp_f1 = arg1->m[4];
    temp_f0 = temp_f3 * temp_f1 + temp_f0;
    temp_f0 = temp_f4 - temp_f0;
    return temp_f0 >= temp_f5;
}

// Sphere vs sphere, radii squared.
extern "C" s32 fn_800AC450(M44* arg0, M44* arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;

    temp_f0 = 0.0f;
    if (arg0->m[5] < temp_f0 || arg1->m[5] < temp_f0) {
        return 0;
    }
    temp_f4 = arg0->m[5] + arg1->m[5];
    temp_f5 = arg0->m[2] - arg1->m[2];
    temp_f4 = arg0->m[3] - arg1->m[3];
    temp_f3 = arg0->m[4] - arg1->m[4];
    temp_f0 = temp_f4 * temp_f4;
    temp_f2 = temp_f5 * temp_f5;
    temp_f1 = temp_f4 * temp_f4;
    temp_f3 = temp_f3 * temp_f3;
    temp_f1 = temp_f2 + temp_f1;
    temp_f1 = temp_f3 + temp_f1;
    return temp_f0 >= temp_f1;
}

// Ray/segment vs box: distance along the plane normal to the box slab.
extern "C" s32 fn_800AC4CC(M44* arg0, M44* arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f1;

    temp_f5 = arg0->m[5];
    if (temp_f5 < 0.0f) {
        return 0;
    }
    temp_f7 = arg0->m[3] - arg1->m[3];
    temp_f6 = arg0->m[2] - arg1->m[2];
    temp_f2 = arg0->m[4] - arg1->m[4];
    temp_f8 = (temp_f2 * arg1->m[7]) + ((temp_f6 * arg1->m[5]) + (temp_f7 * arg1->m[6]));
    temp_f5 = (temp_f8 * temp_f8) + (temp_f5 * temp_f5) - ((temp_f6 * temp_f6) + (temp_f7 * temp_f7) + (temp_f2 * temp_f2));
    if (temp_f5 < 0.0f) {
        return 0;
    }
    if (temp_f5 > 0.0f) {
        var_f1 = sqrt_approx(temp_f5);
    } else {
        var_f1 = temp_f5;
    }
    temp_f2 = temp_f8 - var_f1;
    if (temp_f2 >= 0.0f && temp_f2 <= arg1->m[8]) {
        return 1;
    }
    temp_f1 = temp_f8 + var_f1;
    if (temp_f1 >= 0.0f && temp_f1 <= arg1->m[8]) {
        return 1;
    }
    return 0;
}

// Sphere vs sphere through the pair protocol.
extern "C" s32 fn_800AC618(M44* arg0, M44* arg1) {
    if (arg0->m[5] < 0.0f) {
        return 0;
    }
    return fn_800B0F94(arg1, arg0) != 0;
}

// Sphere vs box: 2 when the sphere contains the box corners, 1 when it
// overlaps, 0 when it misses.
extern "C" s32 fn_800AC66C(M44* arg0, M44* arg1) {
    f32 temp_f10;
    f32 temp_f1_2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f4;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f32 var_f8;

    temp_f1 = arg0->m[5];
    if (temp_f1 < 0.0f) {
        return 0;
    }
    temp_f10 = temp_f1 * temp_f1;
    temp_f6 = arg0->m[2] - arg1->m[2];
    temp_f2_2 = arg0->m[2] - arg1->m[5];
    temp_f7 = arg0->m[3] - arg1->m[3];
    temp_f9 = arg0->m[3] - arg1->m[6];
    temp_f8 = arg0->m[4] - arg1->m[4];
    temp_f3_3 = arg0->m[4] - arg1->m[7];
    var_f6 = temp_f6 * temp_f6;
    var_f7 = temp_f7 * temp_f7;
    var_f8 = temp_f8 * temp_f8;
    temp_f2_3 = temp_f2_2 * temp_f2_2;
    temp_f1_2 = temp_f9 * temp_f9;
    temp_f3_4 = temp_f3_3 * temp_f3_3;
    var_f0 = var_f6 < temp_f2_3 ? temp_f2_3 : var_f6;
    var_f4 = var_f7 < temp_f1_2 ? temp_f1_2 : var_f7;
    var_f5 = var_f8 < temp_f3_4 ? temp_f3_4 : var_f8;
    if (var_f5 + (var_f0 + var_f4) <= temp_f10) {
        return 2;
    }
    var_f6 = var_f6 > temp_f2_3 ? temp_f2_3 : var_f6;
    var_f7 = var_f7 > temp_f1_2 ? temp_f1_2 : var_f7;
    var_f8 = var_f8 > temp_f3_4 ? temp_f3_4 : var_f8;
    if (temp_f10 < var_f8 + (var_f6 + var_f7)) {
        return 0;
    }
    return 1;
}

// Sphere vs sphere with the exact-touch results.
extern "C" s32 fn_800AC770(M44* arg0, M44* arg1) {
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f0;
    f32 temp_f1;

    temp_f5 = arg0->m[5];
    if (temp_f5 < 0.0f) {
        return 0;
    }
    temp_f4 = arg0->m[2] - arg1->m[2];
    temp_f3 = arg0->m[3] - arg1->m[3];
    temp_f4_2 = arg1->m[5];
    temp_f2 = arg0->m[4] - arg1->m[4];
    temp_f1 = (temp_f2 * temp_f2) + ((temp_f4 * temp_f4) + (temp_f3 * temp_f3));
    if (temp_f4_2 <= temp_f5) {
        temp_f0 = temp_f5 - temp_f4_2;
        if (temp_f1 <= temp_f0 * temp_f0) {
            return 2;
        }
    }
    temp_f0_2 = temp_f5 + temp_f4_2;
    if (temp_f1 <= temp_f0_2 * temp_f0_2) {
        return 1;
    }
    return 0;
}

// Box-vs-box through the pair protocol (2 when both, 1 when either).
extern "C" s32 fn_800AC814(M44* arg0, M44* arg1) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    s32 temp_r30;
    s32 temp_r3;

    if (arg0->m[5] < 0.0f) {
        return 0;
    }
    temp_f5 = arg1->m[8];
    temp_r30 = fn_800B0F38(arg0, &arg1->m[2]) != 0;
    temp_f3 = arg1->m[6];
    temp_f4 = (temp_f5 * arg1->m[5]) + arg1->m[2];
    temp_f1 = arg1->m[7];
    temp_f2 = (temp_f5 * temp_f3) + arg1->m[3];
    sp8 = temp_f4;
    spC = temp_f2;
    sp10 = (temp_f5 * temp_f1) + arg1->m[4];
    temp_r3 = fn_800B0F38(arg0, &sp8) != 0;
    if ((temp_r30 != 0) && (temp_r3 != 0)) {
        return 2;
    }
    if ((temp_r30 != 0) || (temp_r3 != 0) || (fn_800B1010(arg0, arg1) != 0)) {
        return 1;
    }
    return 0;
}

// Point vs sphere surface (2 when inside or exactly on it).
extern "C" s32 fn_800AC904(M44* arg0, M44* arg1) {
    f32 temp_f1;

    temp_f1 = arg0->m[5];
    if (temp_f1 < 0.0f) {
        return 0;
    }
    if (((arg0->m[4] - arg1->m[2]) * (arg0->m[4] - arg1->m[2]) +
         (arg0->m[2] - arg1->m[0]) * (arg0->m[2] - arg1->m[0]) +
         (arg0->m[3] - arg1->m[1]) * (arg0->m[3] - arg1->m[1])) <= temp_f1 * temp_f1) {
        return 2;
    }
    return 0;
}

// Segment vs sphere: grow the sphere to the segment when it is not already
// inside, otherwise move it to the segment midpoint.
extern "C" void fn_800AC978(M44* arg0, M44* arg1) {
    f32 buf[24];
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f9;
    f32 var_f4;

    temp_f10 = arg1->m[2];
    temp_f9 = arg1->m[5];
    if (!(temp_f10 > temp_f9)) {
        if (arg0->m[5] < 0.0f) {
            temp_f4 = arg1->m[6];
            temp_f2 = arg1->m[7];
            arg0->m[2] = (0.5f * temp_f10) + (0.5f * temp_f9);
            arg0->m[3] = (0.5f * arg1->m[3]) + (0.5f * temp_f4);
            arg0->m[4] = (0.5f * arg1->m[4]) + (0.5f * temp_f2);
            temp_f3 = arg0->m[2] - temp_f9;
            temp_f0 = arg0->m[3] - temp_f4;
            temp_f2_2 = arg0->m[4] - temp_f2;
            var_f4 = (temp_f2_2 * temp_f2_2) + ((temp_f3 * temp_f3) + (temp_f0 * temp_f0));
            if (var_f4 > 0.0f) {
                var_f4 = sqrt_approx(var_f4);
            }
            arg0->m[5] = var_f4;
            return;
        }
        fn_800A156C(arg1->m, buf);
        fn_800B1144(arg0, (char*) buf, 8);
    }
}

// Sphere vs sphere merge: adopt, grow or average.
extern "C" void fn_800ACAAC(M44* arg0, M44* arg1) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f9;

    temp_f8 = arg1->m[5];
    if (!(temp_f8 < 0.0f)) {
        var_f9 = arg0->m[5];
        if (var_f9 < 0.0f) {
            arg0->m[2] = arg1->m[2];
            arg0->m[3] = arg1->m[3];
            arg0->m[4] = arg1->m[4];
            arg0->m[5] = temp_f8;
            return;
        }
        temp_f6 = arg1->m[3];
        temp_f2 = arg0->m[3] - temp_f6;
        temp_f10 = arg1->m[2];
        temp_f1 = arg0->m[2] - temp_f10;
        temp_f5 = arg1->m[4];
        temp_f3 = arg0->m[4] - temp_f5;
        var_f0 = (temp_f3 * temp_f3) + ((temp_f1 * temp_f1) + (temp_f2 * temp_f2));
        if (var_f0 <= 5e-7f) {
            if (var_f9 > temp_f8) {
            } else {
                var_f9 = temp_f8;
            }
            arg0->m[5] = var_f9;
            return;
        }
        temp_f4 = var_f9 - temp_f8;
        if (var_f0 < (temp_f4 * temp_f4)) {
            if (temp_f8 > var_f9) {
                arg0->m[2] = temp_f10;
                arg0->m[3] = temp_f6;
                arg0->m[4] = temp_f5;
                arg0->m[5] = temp_f8;
            }
        } else {
            if (var_f0 > 0.0f) {
                var_f0 = sqrt_approx(var_f0);
            }
            temp_f9 = arg1->m[5];
            temp_f13 = -temp_f9;
            temp_f31 = 1.0f / var_f0;
            temp_f12 = arg0->m[5];
            temp_f1_2 = temp_f1 * temp_f31;
            temp_f2_2 = temp_f2 * temp_f31;
            temp_f3_2 = temp_f3 * temp_f31;
            arg0->m[2] = (0.5f * ((temp_f12 * temp_f1_2) + arg0->m[2])) + (0.5f * ((temp_f13 * temp_f1_2) + arg1->m[2]));
            arg0->m[3] = (0.5f * ((temp_f12 * temp_f2_2) + arg0->m[3])) + (0.5f * ((temp_f13 * temp_f2_2) + arg1->m[3]));
            arg0->m[4] = (0.5f * ((temp_f12 * temp_f3_2) + arg0->m[4])) + (0.5f * ((temp_f13 * temp_f3_2) + arg1->m[4]));
            arg0->m[5] = 0.5f * (temp_f9 + (var_f0 + arg0->m[5]));
        }
    }
}

// Sphere vs box through the pair protocol (the B0F38 pair + B1010).
extern "C" void fn_800ACC84(void* arg0, M44* arg1) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;

    fn_800B10E8(arg0, &arg1->m[2]);
    temp_f5 = arg1->m[8];
    temp_f3 = arg1->m[6];
    temp_f4 = (temp_f5 * arg1->m[5]) + arg1->m[2];
    temp_f1 = arg1->m[7];
    temp_f2 = (temp_f5 * temp_f3) + arg1->m[3];
    sp8 = temp_f4;
    spC = temp_f2;
    sp10 = (temp_f5 * temp_f1) + arg1->m[4];
    fn_800B10E8(arg0, &sp8);
}

// Point vs sphere: move the sphere centre onto the point (or just touch it).
extern "C" void fn_800ACD00(M44* arg0, M44* arg1) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f9;
    f32 var_f7;

    temp_f0 = arg0->m[5];
    if (temp_f0 < 0.0f) {
        arg0->m[2] = arg1->m[0];
        arg0->m[3] = arg1->m[1];
        arg0->m[4] = arg1->m[2];
        arg0->m[5] = 0.0f;
        return;
    }
    temp_f6 = arg0->m[2] - arg1->m[0];
    temp_f4 = arg0->m[3] - arg1->m[1];
    temp_f3 = arg0->m[4] - arg1->m[2];
    var_f7 = (temp_f3 * temp_f3) + ((temp_f6 * temp_f6) + (temp_f4 * temp_f4));
    if (var_f7 > temp_f0 * temp_f0) {
        if (var_f7 > 0.0f) {
            var_f7 = sqrt_approx(var_f7);
        }
        temp_f11 = arg0->m[2];
        temp_f0_2 = arg0->m[5] / var_f7;
        temp_f10 = arg1->m[0];
        temp_f2 = arg1->m[1];
        temp_f4_2 = arg0->m[3];
        temp_f6_2 = arg1->m[2];
        temp_f9 = arg0->m[4];
        arg0->m[2] = (0.5f * (temp_f11 + ((temp_f11 - temp_f10) * temp_f0_2))) + (0.5f * temp_f10);
        arg0->m[3] = (0.5f * (temp_f4_2 + ((temp_f4_2 - temp_f2) * temp_f0_2))) + (0.5f * temp_f2);
        arg0->m[4] = (0.5f * (temp_f9 + ((temp_f9 - temp_f6_2) * temp_f0_2))) + (0.5f * temp_f6_2);
        arg0->m[5] = 0.5f * (var_f7 + arg0->m[5]);
    }
}
