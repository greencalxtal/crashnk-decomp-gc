// REL unit .text 0x25B7A4..0x25BF20: fn_1_25B7A4
// ctor (fn_1_258D58 base with mode 2, stamp
// lbl_1_data_35A60, three fn_80007024 2x16B arrays
// at +0x30/+0x50/+0x70, identity-ish float fields
// 0.0f/1.0f from lbl_1_rodata_19F98/19F9C, zero
// bytes at +0x90/+0x91); fn_1_25B8AC basis builder
// (fn_1_259004 matrices, fabs<0.57 cross branch with
// explicit 0.0f/1.0f factors, sqrtApprox normalize,
// fn_1_2F179C/fn_1_2F1DAC/fn_1_2F1D44 transforms into
// +0x30..+0x8C, fn_1_258F78 finish); fn_1_25BCF4
// params builder (fn_80007024 arrays, field copies
// from arg0, fn_1_2592AC setup, slot-13 call or
// fn_1_236D64+fn_1_29AF44 creation at +0x14).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_35A60[];
extern f32 lbl_1_rodata_19F98;
extern f32 lbl_1_rodata_19F9C;
extern float __float_nan;

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef void (*Slot13Fn)(void* self, void* params);

static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern "C" {
void fn_1_2493F0(void);
void fn_1_25BF20(void);
void fn_1_25BF24(void);
void* fn_1_25B7A4(void* arg0, void* a, void* b);
void fn_1_25B8AC(void* arg0, void* arg1, f32* arg2);
void fn_1_25BCF4(void* arg0, void* arg1);
void fn_1_258D58(void* self, void* a, void* b, s32 n);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
void fn_1_259004(void* arg0, void* out);
void fn_1_2F179C(f32* out, void* b, void* a);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1D44(f32* out, void* a, void* b);
void fn_1_258F78(void* self);
void fn_1_2592AC(void* out, void* arg1, void* rodata, f32 one);
void* fn_1_236D64(u32 size, int align);
void fn_1_29AF44(void* self, void* arg1, void* params, s32 a, s32 b);
}

extern "C" void* fn_1_25B7A4(void* arg0_, void* a, void* b) {
    char* arg0 = (char*)arg0_;
    fn_1_258D58(arg0_, a, b, 2);
    *(void**)(arg0 + 0) = lbl_1_data_35A60;
    fn_80007024(arg0 + 0x30, (void*)&fn_1_2493F0, 0, 0x10, 2);
    fn_80007024(arg0 + 0x50, (void*)&fn_1_2493F0, 0, 0x10, 2);
    fn_80007024(arg0 + 0x70, (void*)&fn_1_2493F0, 0, 0x10, 2);
    *(u8*)(arg0 + 0x90) = 0;
    *(u8*)(arg0 + 0x91) = 0;
    f32 zero = lbl_1_rodata_19F98;
    f32 one = lbl_1_rodata_19F9C;
    *(f32*)(arg0 + 0x94) = zero;
    *(f32*)(arg0 + 0x98) = zero;
    *(f32*)(arg0 + 0x9C) = one;
    *(f32*)(arg0 + 0x38) = zero;
    *(f32*)(arg0 + 0x34) = zero;
    *(f32*)(arg0 + 0x30) = zero;
    *(f32*)(arg0 + 0x48) = zero;
    *(f32*)(arg0 + 0x44) = zero;
    *(f32*)(arg0 + 0x40) = zero;
    *(f32*)(arg0 + 0x50) = one;
    *(f32*)(arg0 + 0x54) = zero;
    *(f32*)(arg0 + 0x58) = zero;
    *(f32*)(arg0 + 0x60) = one;
    *(f32*)(arg0 + 0x64) = zero;
    *(f32*)(arg0 + 0x68) = zero;
    *(f32*)(arg0 + 0x78) = zero;
    *(f32*)(arg0 + 0x74) = zero;
    *(f32*)(arg0 + 0x70) = zero;
    *(f32*)(arg0 + 0x88) = zero;
    *(f32*)(arg0 + 0x84) = zero;
    *(f32*)(arg0 + 0x80) = zero;
    return arg0_;
}

extern "C" void fn_1_25B8AC(void* arg0_, void* arg1, f32* arg2) {
    char* arg0 = (char*)arg0_;
    struct Mats { void* a; void* b; } mats;
    fn_1_259004(arg0_, &mats);
    f32 u[4];
    f32 ambient;
    f32 x = arg2[0];
    if (fabsf(x) < 0.57f) {
        f32 y = arg2[1];
        f32 z = arg2[2];
        u[0] = (y * 0.0f) - (z * 0.0f);
        u[1] = (z * 1.0f) - (x * 0.0f);
        u[2] = -((y * 1.0f) - (x * 0.0f));
        u[3] = ambient;
    } else {
        f32 y = arg2[1];
        f32 z = arg2[2];
        u[0] = -((z * 1.0f) - (y * 0.0f));
        u[1] = (z * 0.0f) - (x * 0.0f);
        u[2] = (x * 1.0f) - (y * 0.0f);
        u[3] = ambient;
    }
    f32 len2 = ((u[0] * u[0]) + (u[1] * u[1])) + (u[2] * u[2]);
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (len2 < 0.0f) {
        len = __float_nan;
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        u[0] *= inv;
        u[1] *= inv;
        u[2] *= inv;
    }
    f32 matA[12];
    f32 matB[12];
    char* ptrA = (char*)mats.a;
    char* ptrB = (char*)mats.b;
    for (s32 i = 0; i < 12; i++) {
        matA[i] = *(f32*)(ptrA + 0xE0 + i * 4);
        matB[i] = *(f32*)(ptrB + 0xE0 + i * 4);
    }
    fn_1_2F179C(matA, mats.b, mats.a);
    fn_1_2F179C(matB, mats.b, mats.a);
    f32 out70[4];
    fn_1_2F1DAC(out70, matA, arg1);
    *(f32*)(arg0 + 0x30) = out70[0];
    *(f32*)(arg0 + 0x34) = out70[1];
    *(f32*)(arg0 + 0x38) = out70[2];
    *(f32*)(arg0 + 0x3C) = out70[3];
    f32 out60[4];
    fn_1_2F1DAC(out60, matB, arg1);
    *(f32*)(arg0 + 0x40) = out60[0];
    *(f32*)(arg0 + 0x44) = out60[1];
    *(f32*)(arg0 + 0x48) = out60[2];
    *(f32*)(arg0 + 0x4C) = out60[3];
    f32 out50[4];
    fn_1_2F1D44(out50, matA, arg2);
    *(f32*)(arg0 + 0x50) = out50[0];
    *(f32*)(arg0 + 0x54) = out50[1];
    *(f32*)(arg0 + 0x58) = out50[2];
    *(f32*)(arg0 + 0x5C) = out50[3];
    f32 out40[4];
    fn_1_2F1D44(out40, matB, arg2);
    *(f32*)(arg0 + 0x60) = out40[0];
    *(f32*)(arg0 + 0x64) = out40[1];
    *(f32*)(arg0 + 0x68) = out40[2];
    *(f32*)(arg0 + 0x6C) = out40[3];
    f32 out30[4];
    fn_1_2F1D44(out30, matA, u);
    *(f32*)(arg0 + 0x70) = out30[0];
    *(f32*)(arg0 + 0x74) = out30[1];
    *(f32*)(arg0 + 0x78) = out30[2];
    *(f32*)(arg0 + 0x7C) = out30[3];
    f32 out20[4];
    fn_1_2F1D44(out20, matB, u);
    *(f32*)(arg0 + 0x80) = out20[0];
    *(f32*)(arg0 + 0x84) = out20[1];
    *(f32*)(arg0 + 0x88) = out20[2];
    *(f32*)(arg0 + 0x8C) = out20[3];
    fn_1_258F78(arg0_);
}

extern "C" void fn_1_25BCF4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    f32 zero = lbl_1_rodata_19F98;
    f32 one = lbl_1_rodata_19F9C;
    char params[0x80];
    *(u8*)(params + 0x08) = 0;
    *(u8*)(params + 0x09) = 0;
    *(f32*)(params + 0x0C) = zero;
    *(f32*)(params + 0x10) = zero;
    *(f32*)(params + 0x14) = one;
    fn_80007024(params + 0x20, (void*)&fn_1_25BF24, 0, 0x20, 2);
    fn_80007024(params + 0x60, (void*)&fn_1_25BF20, 0, 0x10, 2);
    *(f32*)(params + 0x04) = one;
    *(f32*)(params + 0x00) = one;
    *(f32*)(params + 0x28) = zero;
    *(f32*)(params + 0x24) = zero;
    *(f32*)(params + 0x20) = zero;
    *(f32*)(params + 0x38) = zero;
    *(f32*)(params + 0x34) = zero;
    *(f32*)(params + 0x30) = zero;
    *(f32*)(params + 0x48) = zero;
    *(f32*)(params + 0x44) = zero;
    *(f32*)(params + 0x40) = zero;
    *(f32*)(params + 0x58) = zero;
    *(f32*)(params + 0x54) = zero;
    *(f32*)(params + 0x50) = zero;
    *(f32*)(params + 0x68) = zero;
    *(f32*)(params + 0x64) = zero;
    *(f32*)(params + 0x60) = zero;
    *(f32*)(params + 0x78) = zero;
    *(f32*)(params + 0x74) = zero;
    *(f32*)(params + 0x70) = zero;
    *(f32*)(params + 0x00) = *(f32*)(arg0 + 0x24);
    *(f32*)(params + 0x04) = *(f32*)(arg0 + 0x28);
    *(f32*)(params + 0x20) = *(f32*)(arg0 + 0x30);
    *(f32*)(params + 0x24) = *(f32*)(arg0 + 0x34);
    *(f32*)(params + 0x28) = *(f32*)(arg0 + 0x38);
    *(f32*)(params + 0x40) = *(f32*)(arg0 + 0x40);
    *(f32*)(params + 0x44) = *(f32*)(arg0 + 0x44);
    *(f32*)(params + 0x48) = *(f32*)(arg0 + 0x48);
    *(f32*)(params + 0x30) = *(f32*)(arg0 + 0x50);
    *(f32*)(params + 0x34) = *(f32*)(arg0 + 0x54);
    *(f32*)(params + 0x38) = *(f32*)(arg0 + 0x58);
    *(f32*)(params + 0x50) = *(f32*)(arg0 + 0x60);
    *(f32*)(params + 0x54) = *(f32*)(arg0 + 0x64);
    *(f32*)(params + 0x58) = *(f32*)(arg0 + 0x68);
    *(f32*)(params + 0x60) = *(f32*)(arg0 + 0x70);
    *(f32*)(params + 0x64) = *(f32*)(arg0 + 0x74);
    *(f32*)(params + 0x68) = *(f32*)(arg0 + 0x78);
    *(f32*)(params + 0x70) = *(f32*)(arg0 + 0x80);
    *(f32*)(params + 0x74) = *(f32*)(arg0 + 0x84);
    *(f32*)(params + 0x78) = *(f32*)(arg0 + 0x88);
    fn_1_2592AC(params + 0x08, arg0 + 0x90, &lbl_1_rodata_19F9C, one);
    void* existing = *(void**)(arg0 + 0x14);
    if (existing != 0) {
        ((Slot13Fn*)(*(char**)existing))[13](existing, params);
        return;
    }
    s32 local10[2];
    fn_1_259004(arg0_, local10);
    void* obj_ = fn_1_236D64(0xB0, 0);
    char* obj = (char*)obj_;
    *(s32*)(obj + 4) = 0xB0;
    if (obj != 0) {
        fn_1_29AF44(obj_, arg1, params, local10[0], local10[1]);
    }
    *(void**)(arg0 + 0x14) = obj_;
}
