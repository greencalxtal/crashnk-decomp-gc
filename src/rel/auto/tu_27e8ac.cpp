// main_rel unit .text 0x27E8AC-0x27F04C
// fn_1_27E8AC(point, objRef, out, state): Havok GJK-style closest
// point between a point and the transformed support set kept in
// state. state+0x00: point pointers, state+0x10: vertex pointers,
// state+0x20: count (max 4). Builds the simplex differences in
// B[k] = P_k - M*V_k (M = *objRef + 0x150), solves barycentrics
// through fn_1_27B354, adds a support vertex through fn_1_27F7F4
// while the squared length keeps falling, and writes the normalised
// closest direction, the distance and the two witness points into out.
// Returns the distance, or -1 on a degenerate step.
// Retail reads registers that this function never sets (caller's f28,
// f31, f30 and the stack word local 0x8C); those lanes are stored as 0.0.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern float lbl_1_rodata_1AB48;   // -1.0f
extern float lbl_1_rodata_1AB4C;   // 0.0f
extern float lbl_1_rodata_1AB50;   // squared-length threshold (1e-10)
extern float lbl_1_rodata_1AB70;   // 1.0f
extern float lbl_1_rodata_1AB74;   // 0.5f
extern double lbl_1_rodata_1AB68;  // lower bound for the sqrt classification
extern f32 lbl_1_rodata_1ABB4[4];  // barycentric seed vector
extern f32 lbl_1_bss_66BCC;        // initial best squared length
extern f32 lbl_1_bss_68C50[4];     // seed for the witness sums
extern f32 __float_nan;

extern "C" {
void* fn_1_27F7F4(void* self, f32* n, s32 idx);
void fn_1_28EE64(void* self);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
int fn_1_27B354(f32* p, void* state, f32* bary);
}

// sqrt for a squared length; non-positive values pass through or go to NaN
static f32 sqrt_or_nan(f32 x) {
    if (x > lbl_1_rodata_1AB4C) {
        return sqrtf(x);
    }
    if (x >= lbl_1_rodata_1AB68) {
        return x;
    }
    return __float_nan;
}

extern "C" f32 fn_1_27E8AC(void* arg0, void** arg1, void* arg2, void* arg3) {
    char* st = (char*)arg3;
    f32* out = (f32*)arg2;
    f32 B[4][4];
    f32 lam[4];
    f32 sum[4];
    f32 pm[4];
    f32 V[4];
    f32 W[4];
    f32 prev;
    f32 best;
    f32 dot;
    f32 dist;
    f32 half;
    f32 len;
    f32 inv;
    void* obj;
    s32 n;
    s32 i;
    s32 k;
    s32 c;

    // first sample: seed the state with the point and its first vertex
    if (*(s32*)(st + 0x20) == 0) {
        obj = *arg1;
        fn_1_28EE64(obj);
        {
            f32* pos = (f32*)((char*)obj + 0x174);
            f32* P = (f32*)arg0;
            pm[0] = P[0] - pos[0];
            pm[1] = P[1] - pos[1];
            pm[2] = P[2] - pos[2];
            pm[3] = 0.0f; // retail: caller's f28 (uninitialised)
        }
        ((void**)st)[0] = arg0;
        *(s32*)(st + 0x20) = 1;
        ((void**)(st + 0x10))[0] = fn_1_27F7F4(arg1, pm, 0);
    }

    // B[i] = P_i - M*V_i, walked from the top entry down
    n = *(s32*)(st + 0x20);
    for (i = n - 1; i >= 0; --i) {
        obj = *arg1;
        fn_1_28EE64(obj);
        fn_1_2F1DAC(W, (char*)obj + 0x150, ((void**)(st + 0x10))[i]);
        {
            f32* Pi = (f32*)((void**)st)[i];
            B[i][0] = Pi[0] - W[0];
            B[i][1] = Pi[1] - W[1];
            B[i][2] = Pi[2] - W[2];
            B[i][3] = 0.0f; // retail: caller's f31 (uninitialised)
        }
    }

    best = lbl_1_bss_66BCC;
    for (;;) {
        for (c = 0; c < 4; ++c) {
            lam[c] = lbl_1_rodata_1ABB4[c];
        }
        if ((u8)fn_1_27B354(&B[0][0], arg3, lam) == 0) {
            return lbl_1_rodata_1AB48;
        }

        n = *(s32*)(st + 0x20);
        sum[0] = 0.0f;
        sum[1] = 0.0f;
        sum[2] = 0.0f;
        for (k = n - 1; k >= 0; --k) {
            sum[0] = sum[0] + lam[k] * B[k][0];
            sum[1] = sum[1] + lam[k] * B[k][1];
            sum[2] = sum[2] + lam[k] * B[k][2];
        }
        dot = (sum[0] * sum[0] + sum[1] * sum[1]) + sum[2] * sum[2];

        prev = best;
        best = dot;
        if (!(dot < prev)) {
            break;
        }
        if (dot < lbl_1_rodata_1AB50) {
            return lbl_1_rodata_1AB48;
        }

        // add the support vertex for direction sum at slot n
        ((void**)st)[n] = arg0;
        ((void**)(st + 0x10))[n] = fn_1_27F7F4(arg1, sum, n);
        obj = *arg1;
        fn_1_28EE64(obj);
        fn_1_2F1DAC(V, (char*)obj + 0x150, ((void**)(st + 0x10))[n]);
        {
            f32* Pn = (f32*)arg0;
            B[n][0] = Pn[0] - V[0];
            B[n][1] = Pn[1] - V[1];
            B[n][2] = Pn[2] - V[2];
            B[n][3] = 0.0f; // retail: caller's f30 (uninitialised)
        }
        *(s32*)(st + 0x20) = n + 1;
    }

    dist = sqrt_or_nan(prev);

    out[17] = dist;
    out[0] = sum[0];
    out[1] = sum[1];
    out[2] = sum[2];
    out[3] = 0.0f; // retail: stack word local 0x8C, never written

    len = sqrt_or_nan((out[0] * out[0] + out[1] * out[1]) + out[2] * out[2]);
    if (len != 0.0f) {
        inv = lbl_1_rodata_1AB70 / len;
        out[0] = out[0] * inv;
        out[1] = out[1] * inv;
        out[2] = out[2] * inv;
    }

    for (c = 0; c < 4; ++c) {
        out[8 + c] = lbl_1_bss_68C50[c];
        out[12 + c] = lbl_1_bss_68C50[c];
    }
    for (k = n - 1; k >= 0; --k) {
        f32* Pk = (f32*)((void**)st)[k];
        f32* Vk = (f32*)((void**)(st + 0x10))[k];
        out[8] = out[8] + lam[k] * Pk[0];
        out[9] = out[9] + lam[k] * Pk[1];
        out[10] = out[10] + lam[k] * Pk[2];
        out[12] = out[12] + lam[k] * Vk[0];
        out[13] = out[13] + lam[k] * Vk[1];
        out[14] = out[14] + lam[k] * Vk[2];
    }

    ((u8*)out)[0x40] = 1;
    out[4] = out[8];
    out[5] = out[9];
    out[6] = out[10];
    out[7] = out[11];
    half = lbl_1_rodata_1AB74 * dist;
    out[4] = out[4] - half * out[0];
    out[5] = out[5] - half * out[1];
    out[6] = out[6] - half * out[2];

    return out[17];
}
