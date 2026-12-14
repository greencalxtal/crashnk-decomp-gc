// REL unit .text 0x2561E8..0x256A04: fn_1_2561E8
// tagged-value descent (switch on arg0+0xC: case 0
// emits fn_1_256A04 + fn_1_256DA8(fn_1_2528A4(cur));
// case 1 loops fn_1_252910(&local, 0x12ABCDEF, 0)
// nodes with fn_1_2528AC cleanup and fn_1_256CC0
// appends, written as the retail 9-level nest with
// the recursive call at the deepest level);
// fn_1_2566A8 emits (s32)arg1[0] + arg1[1] via
// fn_1_256BC8; fn_1_256704 builds the scaled vec
// (fn_80082188 gate, sqrtApprox of 1-x^2, sign flip)
// or zeros, then four fn_1_256BC8 emits; fn_1_256920
// emits arg1[0..2] via fn_1_256BC8.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern f32 lbl_1_rodata_19BA8;

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" {
void* fn_1_2561E8(void* arg0, void* arg1);
s32 fn_1_2566A8(s32 arg0, void* arg1);
void* fn_1_256704(void* arg0, void* arg1);
s32 fn_1_256920(s32 arg0, void* arg1);
void fn_1_256A04(void* arg0);
void* fn_1_256DA8(void* arg0, s32 val);
void fn_1_256CC0(void* arg0, s32 val);
u8 fn_1_252764(void* p);
s32 fn_1_2528A4(void* p);
s32 fn_1_252774(void* p);
void fn_1_252910(void* out, s32 tag, s32 zero);
void fn_1_2528AC(void* p, s32 minus1);
void* fn_1_256BC8(void* self, f64 val);
f64 fn_80082188(f32 x);
}

extern "C" void* fn_1_2561E8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char sp68[12];
    char sp5C[12];
    char sp50[12];
    char sp44[12];
    char sp38[12];
    char sp2C[12];
    char sp20[12];
    char sp14[12];
    char sp8[12];
    switch (*(s32*)(arg0 + 0xC)) {
    case 0:
        fn_1_256A04(arg0);
        fn_1_256DA8(arg0, fn_1_2528A4(arg1));
        break;
    case 1:
        if (fn_1_252764(arg1) != 0) {
            fn_1_252910(&sp68, 0x12ABCDEF, 0);
            switch (*(s32*)(arg0 + 0xC)) {
            case 0:
                fn_1_256A04(arg0);
                fn_1_256DA8(arg0, fn_1_2528A4(&sp68));
                break;
            case 1:
                if (fn_1_252764(&sp68) != 0) {
                    fn_1_252910(&sp5C, 0x12ABCDEF, 0);
                    switch (*(s32*)(arg0 + 0xC)) {
                    case 0:
                        fn_1_256A04(arg0);
                        fn_1_256DA8(arg0, fn_1_2528A4(&sp5C));
                        break;
                    case 1:
                        if (fn_1_252764(&sp5C) != 0) {
                            fn_1_252910(&sp50, 0x12ABCDEF, 0);
                            switch (*(s32*)(arg0 + 0xC)) {
                            case 0:
                                fn_1_256A04(arg0);
                                fn_1_256DA8(arg0, fn_1_2528A4(&sp50));
                                break;
                            case 1:
                                if (fn_1_252764(&sp50) != 0) {
                                    fn_1_252910(&sp44, 0x12ABCDEF, 0);
                                    switch (*(s32*)(arg0 + 0xC)) {
                                    case 0:
                                        fn_1_256A04(arg0);
                                        fn_1_256DA8(arg0, fn_1_2528A4(&sp44));
                                        break;
                                    case 1:
                                        if (fn_1_252764(&sp44) != 0) {
                                            fn_1_252910(&sp38, 0x12ABCDEF, 0);
                                            switch (*(s32*)(arg0 + 0xC)) {
                                            case 0:
                                                fn_1_256A04(arg0);
                                                fn_1_256DA8(arg0, fn_1_2528A4(&sp38));
                                                break;
                                            case 1:
                                                if (fn_1_252764(&sp38) != 0) {
                                                    fn_1_252910(&sp2C, 0x12ABCDEF, 0);
                                                    switch (*(s32*)(arg0 + 0xC)) {
                                                    case 0:
                                                        fn_1_256A04(arg0);
                                                        fn_1_256DA8(arg0, fn_1_2528A4(&sp2C));
                                                        break;
                                                    case 1:
                                                        if (fn_1_252764(&sp2C) != 0) {
                                                            fn_1_252910(&sp20, 0x12ABCDEF, 0);
                                                            switch (*(s32*)(arg0 + 0xC)) {
                                                            case 0:
                                                                fn_1_256A04(arg0);
                                                                fn_1_256DA8(arg0, fn_1_2528A4(&sp20));
                                                                break;
                                                            case 1:
                                                                if (fn_1_252764(&sp20) != 0) {
                                                                    fn_1_252910(&sp14, 0x12ABCDEF, 0);
                                                                    switch (*(s32*)(arg0 + 0xC)) {
                                                                    case 0:
                                                                        fn_1_256A04(arg0);
                                                                        fn_1_256DA8(arg0, fn_1_2528A4(&sp14));
                                                                        break;
                                                                    case 1:
                                                                        if (fn_1_252764(&sp14) != 0) {
                                                                            fn_1_252910(&sp8, 0x12ABCDEF, 0);
                                                                            fn_1_2561E8(arg0, &sp8);
                                                                            fn_1_2528AC(&sp8, -1);
                                                                        }
                                                                        fn_1_256CC0(arg0, fn_1_252774(&sp14));
                                                                        break;
                                                                    }
                                                                    fn_1_2528AC(&sp14, -1);
                                                                }
                                                                fn_1_256CC0(arg0, fn_1_252774(&sp20));
                                                                break;
                                                            }
                                                            fn_1_2528AC(&sp20, -1);
                                                        }
                                                        fn_1_256CC0(arg0, fn_1_252774(&sp2C));
                                                        break;
                                                    }
                                                    fn_1_2528AC(&sp2C, -1);
                                                }
                                                fn_1_256CC0(arg0, fn_1_252774(&sp38));
                                                break;
                                            }
                                            fn_1_2528AC(&sp38, -1);
                                        }
                                        fn_1_256CC0(arg0, fn_1_252774(&sp44));
                                        break;
                                    }
                                    fn_1_2528AC(&sp44, -1);
                                }
                                fn_1_256CC0(arg0, fn_1_252774(&sp50));
                                break;
                            }
                            fn_1_2528AC(&sp50, -1);
                        }
                        fn_1_256CC0(arg0, fn_1_252774(&sp5C));
                        break;
                    }
                    fn_1_2528AC(&sp5C, -1);
                }
                fn_1_256CC0(arg0, fn_1_252774(&sp68));
                break;
            }
            fn_1_2528AC(&sp68, -1);
        }
        fn_1_256CC0(arg0, fn_1_252774(arg1));
        break;
    }
    return arg0_;
}

extern "C" s32 fn_1_2566A8(s32 arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    s32 v0 = *(s32*)(arg1 + 0);
    f64 sum = (f64)v0 + (f64)*(f32*)(arg1 + 4);
    fn_1_256BC8((void*)arg0, sum);
    return arg0;
}

extern "C" void* fn_1_256704(void* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    f32 x = *(f32*)(arg1 + 0);
    f32 ax = x;
    if (ax <= 0.0f) {
        ax = -ax;
    }
    f32 head = (f32)fn_80082188(ax) * 2.0f;
    f32* vec;
    f32 vecA[4];
    f32 vecB[4];
    if (head != 0.0f) {
        f32 v5 = 1.0f - (x * x);
        f32 len = v5;
        if (v5 > 0.0f) {
            len = sqrtApprox(v5);
        } else if (v5 < 0.0f) {
            len = __float_nan;
        } else if (!(v5 >= 0.0f)) {
            len = __float_nan;
        }
        if (x < 0.0f) {
            len = -len;
        }
        f32 ambient;
        f32 inv = 1.0f / len;
        vecA[0] = inv * *(f32*)(arg1 + 0x10);
        vecA[1] = inv * *(f32*)(arg1 + 0x14);
        vecA[2] = inv * *(f32*)(arg1 + 0x18);
        vecA[3] = ambient;
        vec = vecA;
    } else {
        vecB[0] = 0.0f;
        vecB[1] = 0.0f;
        vecB[2] = 0.0f;
        vec = vecB;
    }
    fn_1_256BC8(arg0, (f64)head);
    fn_1_256BC8(arg0, (f64)vec[0]);
    fn_1_256BC8(arg0, (f64)vec[1]);
    fn_1_256BC8(arg0, (f64)vec[2]);
    return arg0;
}

extern "C" s32 fn_1_256920(s32 arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    fn_1_256BC8((void*)arg0, (f64)*(f32*)(arg1 + 0));
    fn_1_256BC8((void*)arg0, (f64)*(f32*)(arg1 + 4));
    fn_1_256BC8((void*)arg0, (f64)*(f32*)(arg1 + 8));
    return arg0;
}
