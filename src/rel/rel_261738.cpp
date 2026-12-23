// REL unit .text 0x261738..0x261F5C: fn_1_261738
// ctor (fn_1_258D58 base mode 5, stamp
// lbl_1_data_36068, fn_80007024 arrays at
// +0x60/+0x80, identity float fields from
// lbl_1_rodata_1A4E0/1A4E4); fn_1_261850 basis
// builder (fn_1_259004 matrices copied from
// +0xE0, fn_1_2F1884 composes, fn_1_2F1DAC/D44
// transforms into +0x60..+0xBC, two cross
// products into +0xA0..+0xA8 with ambient at
// +0xAC, sqrtApprox normalize, fn_1_258F78);
// fn_1_261D24 params builder (two fn_1_2592AC
// setups, fn_80007024 arrays, field copies,
// slot-13 call or fn_1_2986CC creation).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern char lbl_1_data_36068[];
extern f32 lbl_1_rodata_1A4E0;
extern f32 lbl_1_rodata_1A4E4;

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef void (*Slot13Fn)(void* self, void* params);

extern "C" {
void fn_1_2493F0(void);
void fn_1_25BF20(void);
void* fn_1_261738(void* arg0);
void fn_1_261850(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_261D24(void* arg0, void* arg1);
void fn_1_258D58(void* self, void* a, void* b, s32 n);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
void fn_1_259004(void* arg0, void* out);
void fn_1_2592AC(void* out, void* arg1, void* rodata, f32 one);
void fn_1_2F1884(f32* out, f32* src);
void fn_1_2F1DAC(f32* out, f32* transform, void* point);
void fn_1_2F1D44(f32* out, f32* a, void* b);
void fn_1_258F78(void* self);
void* fn_1_236D64(u32 size, int align);
void fn_1_2986CC(void* self, void* arg1, void* params, s32 a, s32 b);
}

extern "C" void* fn_1_261738(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_258D58(arg0_, 0, 0, 5);
    *(void**)(arg0 + 0) = lbl_1_data_36068;
    f32 zero = lbl_1_rodata_1A4E0;
    f32 one = lbl_1_rodata_1A4E4;
    *(u8*)(arg0 + 0x2C) = 0;
    *(u8*)(arg0 + 0x2D) = 0;
    *(f32*)(arg0 + 0x30) = zero;
    *(f32*)(arg0 + 0x34) = zero;
    *(f32*)(arg0 + 0x38) = one;
    *(u8*)(arg0 + 0x44) = 0;
    *(u8*)(arg0 + 0x45) = 0;
    *(f32*)(arg0 + 0x48) = zero;
    *(f32*)(arg0 + 0x4C) = zero;
    *(f32*)(arg0 + 0x50) = one;
    fn_80007024(arg0 + 0x60, (void*)&fn_1_2493F0, 0, 0x10, 2);
    fn_80007024(arg0 + 0x80, (void*)&fn_1_2493F0, 0, 0x10, 2);
    *(f32*)(arg0 + 0x68) = zero;
    *(f32*)(arg0 + 0x64) = zero;
    *(f32*)(arg0 + 0x60) = zero;
    *(f32*)(arg0 + 0x78) = zero;
    *(f32*)(arg0 + 0x74) = zero;
    *(f32*)(arg0 + 0x70) = zero;
    *(f32*)(arg0 + 0x80) = one;
    *(f32*)(arg0 + 0x84) = zero;
    *(f32*)(arg0 + 0x88) = zero;
    *(f32*)(arg0 + 0x90) = one;
    *(f32*)(arg0 + 0x94) = zero;
    *(f32*)(arg0 + 0x98) = zero;
    *(f32*)(arg0 + 0xA0) = zero;
    *(f32*)(arg0 + 0xA4) = one;
    *(f32*)(arg0 + 0xA8) = zero;
    *(f32*)(arg0 + 0xB0) = zero;
    *(f32*)(arg0 + 0xB4) = one;
    *(f32*)(arg0 + 0xB8) = zero;
    return arg0_;
}

extern "C" void fn_1_261850(void* arg0_, void* arg1, void* arg2,
                            void* arg3) {
    char* arg0 = (char*)arg0_;
    struct Mats { void* a; void* b; } mats;
    fn_1_259004(arg0_, &mats);
    f32 matA[12];
    f32 matB[12];
    char* ptrA = (char*)mats.a;
    char* ptrB = (char*)mats.b;
    for (s32 i = 0; i < 12; i++) {
        matA[i] = *(f32*)(ptrA + 0xE0 + i * 4);
        matB[i] = *(f32*)(ptrB + 0xE0 + i * 4);
    }
    f32 compA[12];
    fn_1_2F1884(compA, matA);
    f32 compB[12];
    f32 tmpCopy[12];
    for (s32 i = 0; i < 12; i++) {
        tmpCopy[i] = compA[i];
    }
    fn_1_2F1884(compB, matB);
    for (s32 i = 0; i < 12; i++) {
        matA[i] = tmpCopy[i];
    }
    f32 out60[4];
    fn_1_2F1DAC(out60, matA, arg1);
    *(f32*)(arg0 + 0x60) = out60[0];
    *(f32*)(arg0 + 0x64) = out60[1];
    *(f32*)(arg0 + 0x68) = out60[2];
    *(f32*)(arg0 + 0x6C) = out60[3];
    f32 out50[4];
    fn_1_2F1DAC(out50, compB, arg1);
    *(f32*)(arg0 + 0x70) = out50[0];
    *(f32*)(arg0 + 0x74) = out50[1];
    *(f32*)(arg0 + 0x78) = out50[2];
    *(f32*)(arg0 + 0x7C) = out50[3];
    f32 out40[4];
    fn_1_2F1D44(out40, matA, arg2);
    *(f32*)(arg0 + 0x80) = out40[0];
    *(f32*)(arg0 + 0x84) = out40[1];
    *(f32*)(arg0 + 0x88) = out40[2];
    *(f32*)(arg0 + 0x8C) = out40[3];
    f32 out30[4];
    fn_1_2F1D44(out30, compB, arg2);
    *(f32*)(arg0 + 0x90) = out30[0];
    *(f32*)(arg0 + 0x94) = out30[1];
    *(f32*)(arg0 + 0x98) = out30[2];
    *(f32*)(arg0 + 0x9C) = out30[3];
    f32 out20[4];
    fn_1_2F1D44(out20, matA, arg3);
    *(f32*)(arg0 + 0xB0) = out20[0];
    *(f32*)(arg0 + 0xB4) = out20[1];
    *(f32*)(arg0 + 0xB8) = out20[2];
    *(f32*)(arg0 + 0xBC) = out20[3];
    f32 ambient;
    f32 ax = *(f32*)(arg0 + 0x80);
    f32 ay = *(f32*)(arg0 + 0x84);
    f32 az = *(f32*)(arg0 + 0x88);
    f32 bx = *(f32*)(arg0 + 0xB0);
    f32 by = *(f32*)(arg0 + 0xB4);
    f32 bz = *(f32*)(arg0 + 0xB8);
    *(f32*)(arg0 + 0xA0) = (by * az) - (bz * ay);
    *(f32*)(arg0 + 0xA4) = (bz * ax) - (bx * az);
    *(f32*)(arg0 + 0xA8) = (bx * ay) - (by * ax);
    *(f32*)(arg0 + 0xAC) = ambient;
    f32 c1x = *(f32*)(arg0 + 0xA0);
    f32 c1y = *(f32*)(arg0 + 0xA4);
    f32 c1z = *(f32*)(arg0 + 0xA8);
    *(f32*)(arg0 + 0xA0) = (ay * c1z) - (az * c1y);
    *(f32*)(arg0 + 0xA4) = (az * c1x) - (ax * c1z);
    *(f32*)(arg0 + 0xA8) = (ax * c1y) - (ay * c1x);
    *(f32*)(arg0 + 0xAC) = ambient;
    f32 len2 = ((*(f32*)(arg0 + 0xA0) * *(f32*)(arg0 + 0xA0)) +
                (*(f32*)(arg0 + 0xA4) * *(f32*)(arg0 + 0xA4))) +
               (*(f32*)(arg0 + 0xA8) * *(f32*)(arg0 + 0xA8));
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
        *(f32*)(arg0 + 0xA0) = *(f32*)(arg0 + 0xA0) * inv;
        *(f32*)(arg0 + 0xA4) = *(f32*)(arg0 + 0xA4) * inv;
        *(f32*)(arg0 + 0xA8) = *(f32*)(arg0 + 0xA8) * inv;
    }
    fn_1_258F78(arg0_);
}

extern "C" void fn_1_261D24(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    f32 zero = lbl_1_rodata_1A4E0;
    f32 one = lbl_1_rodata_1A4E4;
    char params[0xA0];
    *(u8*)(params + 0x08) = 0;
    *(u8*)(params + 0x09) = 0;
    *(f32*)(params + 0x0C) = zero;
    *(f32*)(params + 0x10) = zero;
    *(f32*)(params + 0x14) = one;
    *(u8*)(params + 0x20) = 0;
    *(u8*)(params + 0x21) = 0;
    *(f32*)(params + 0x24) = zero;
    *(f32*)(params + 0x28) = zero;
    *(f32*)(params + 0x2C) = one;
    fn_80007024(params + 0x40, (void*)&fn_1_25BF20, 0, 0x10, 2);
    fn_80007024(params + 0x60, (void*)&fn_1_25BF20, 0, 0x10, 2);
    *(f32*)(params + 0x64) = zero;
    *(f32*)(params + 0x04) = one;
    *(f32*)(params + 0x00) = one;
    *(f32*)(params + 0x60) = one;
    *(f32*)(params + 0x68) = zero;
    *(f32*)(params + 0x70) = one;
    *(f32*)(params + 0x74) = zero;
    *(f32*)(params + 0x78) = zero;
    *(f32*)(params + 0x48) = zero;
    *(f32*)(params + 0x44) = zero;
    *(f32*)(params + 0x40) = zero;
    *(f32*)(params + 0x58) = zero;
    *(f32*)(params + 0x54) = zero;
    *(f32*)(params + 0x50) = zero;
    *(f32*)(params + 0x80) = zero;
    *(f32*)(params + 0x84) = one;
    *(f32*)(params + 0x88) = zero;
    *(f32*)(params + 0x90) = zero;
    *(f32*)(params + 0x94) = one;
    *(f32*)(params + 0x98) = zero;
    *(f32*)(params + 0x00) = *(f32*)(arg0 + 0x24);
    *(f32*)(params + 0x04) = *(f32*)(arg0 + 0x28);
    fn_1_2592AC(params + 0x08, arg0 + 0x2C, &lbl_1_rodata_1A4E4, one);
    fn_1_2592AC(params + 0x20, arg0 + 0x44, &lbl_1_rodata_1A4E4, one);
    *(f32*)(params + 0x40) = *(f32*)(arg0 + 0x60);
    *(f32*)(params + 0x44) = *(f32*)(arg0 + 0x64);
    *(f32*)(params + 0x48) = *(f32*)(arg0 + 0x68);
    *(f32*)(params + 0x50) = *(f32*)(arg0 + 0x70);
    *(f32*)(params + 0x54) = *(f32*)(arg0 + 0x74);
    *(f32*)(params + 0x58) = *(f32*)(arg0 + 0x78);
    *(f32*)(params + 0x60) = *(f32*)(arg0 + 0x80);
    *(f32*)(params + 0x64) = *(f32*)(arg0 + 0x84);
    *(f32*)(params + 0x68) = *(f32*)(arg0 + 0x88);
    *(f32*)(params + 0x70) = *(f32*)(arg0 + 0x90);
    *(f32*)(params + 0x74) = *(f32*)(arg0 + 0x94);
    *(f32*)(params + 0x78) = *(f32*)(arg0 + 0x98);
    *(f32*)(params + 0x80) = *(f32*)(arg0 + 0xA0);
    *(f32*)(params + 0x84) = *(f32*)(arg0 + 0xA4);
    *(f32*)(params + 0x88) = *(f32*)(arg0 + 0xA8);
    *(f32*)(params + 0x90) = *(f32*)(arg0 + 0xB0);
    *(f32*)(params + 0x94) = *(f32*)(arg0 + 0xB4);
    *(f32*)(params + 0x98) = *(f32*)(arg0 + 0xB8);
    void* existing = *(void**)(arg0 + 0x14);
    if (existing != 0) {
        ((Slot13Fn*)(*(char**)existing))[13](existing, params);
        return;
    }
    s32 local10[2];
    fn_1_259004(arg0_, local10);
    void* obj_ = fn_1_236D64(0xE0, 0);
    char* obj = (char*)obj_;
    *(s32*)(obj + 4) = 0xE0;
    if (obj != 0) {
        fn_1_2986CC(obj_, arg1, params, local10[0], local10[1]);
    }
    *(void**)(arg0 + 0x14) = obj_;
}
