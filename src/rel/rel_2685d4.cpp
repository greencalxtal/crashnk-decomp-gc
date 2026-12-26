// REL unit .text 0x2685D4..0x26893C region: fn_1_2685D4
// and fn_1_2685DC are this-8 deleting wrappers;
// fn_1_2685E4 transforms three points from each of two
// index arrays (fn_1_2F1DAC), bounds them through
// fn_1_285868 (result kept at arg0+0x54), stores the
// size at +0x10..+0x18 normalized by sqrtf, ambient w
// at +0x1C/+0x2C and half-sums at +0x20..+0x28, and
// returns the fn_1_285868 result (forced to -1 when
// below 1e-5).

typedef unsigned short u16;
typedef short s16;
typedef float f32;

extern float __float_nan;

typedef double f64;

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" {
int fn_1_2685D4(void* arg0, void* body, int a2, int event);
void* fn_1_2685DC(void* arg0, s16 arg1);
f32 fn_1_2685E4(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                void* arg5, void* arg6, f32 ambient);
int fn_1_265E24(void* self, void* body, int a2, int event);
void* fn_1_266220(void* self, s16 arg1);
void fn_1_2F1DAC(void* out, void* transform, void* point);
f32 fn_1_285868(void* a, void* b, void* c, void* d);
}

extern "C" int fn_1_2685D4(void* arg0, void* body, int a2, int event) {
    return fn_1_265E24((char*)arg0 - 8, body, a2, event);
}

extern "C" void* fn_1_2685DC(void* arg0, s16 arg1) {
    return fn_1_266220((char*)arg0 - 8, arg1);
}

extern "C" f32 fn_1_2685E4(void* arg0_, void* arg1, void* arg2_, void* arg3,
                            void* arg4_, void* arg5, void* arg6,
                            f32 ambient) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    char* arg4 = (char*)arg4_;
    f32 outA[12];
    f32 outB[12];
    for (int i = 0; i < 3; i++) {
        f32 tmpA[4];
        u16 idxA = *(u16*)(arg2 + i * 2);
        fn_1_2F1DAC(tmpA, arg5, (char*)arg1 + ((idxA * 0x10) & 0xFFFF0));
        outA[i * 4 + 0] = tmpA[0];
        outA[i * 4 + 1] = tmpA[1];
        outA[i * 4 + 2] = tmpA[2];
        outA[i * 4 + 3] = tmpA[3];
        f32 tmpB[4];
        u16 idxB = *(u16*)(arg4 + i * 2);
        fn_1_2F1DAC(tmpB, arg6, (char*)arg3 + ((idxB * 0x10) & 0xFFFF0));
        outB[i * 4 + 0] = tmpB[0];
        outB[i * 4 + 1] = tmpB[1];
        outB[i * 4 + 2] = tmpB[2];
        outB[i * 4 + 3] = tmpB[3];
    }
    f32 boundsA[4];
    f32 boundsB[4];
    f32 result = fn_1_285868(outA, outB, boundsA, boundsB);
    *(f32*)(arg0 + 0x54) = result;
    *(f32*)(arg0 + 0x10) = boundsA[0] - boundsB[0];
    *(f32*)(arg0 + 0x14) = boundsA[1] - boundsB[1];
    *(f32*)(arg0 + 0x18) = boundsA[2] - boundsB[2];
    *(f32*)(arg0 + 0x1C) = ambient;
    f32 x = *(f32*)(arg0 + 0x10);
    f32 y = *(f32*)(arg0 + 0x14);
    f32 z = *(f32*)(arg0 + 0x18);
    f32 len2 = (z * z) + ((x * x) + (y * y));
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        *(f32*)(arg0 + 0x10) = x * inv;
        *(f32*)(arg0 + 0x14) = y * inv;
        *(f32*)(arg0 + 0x18) = z * inv;
    }
    f32 center[3];
    center[0] = boundsA[0] + boundsB[0];
    center[1] = boundsA[1] + boundsB[1];
    center[2] = boundsA[2] + boundsB[2];
    *(f32*)(arg0 + 0x20) = 0.5f * center[0];
    *(f32*)(arg0 + 0x24) = 0.5f * center[1];
    *(f32*)(arg0 + 0x28) = 0.5f * center[2];
    *(f32*)(arg0 + 0x2C) = ambient;
    if (result < 0.00001f) {
        result = -1.0f;
    }
    return result;
}
