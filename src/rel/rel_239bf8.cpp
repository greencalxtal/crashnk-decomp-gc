// Only .text 0x239BF8..0x239D38; the neighbours live in other units.
// REL unit .text 0x239BF8..0x23A1C0: fn_1_239BF8 teardown chain
// (34214 level with fn_1_23A420 on the +0x1C sub-object, then
// the 341F0/33EE0/33EC4/33E84 levels); fn_1_239D04 copies a
// pair and calls fn_1_239D38; fn_1_239D38 sweeps the 0x2C-stride
// entries computing a per-kind vector length, range-checking it
// against entry+0x14/0x18, wrapping the fractional pair against
// entry+0x24/0x28, and storing through slot 0xC when the pair
// exceeds the input pair; fn_1_23A184/fn_1_23A198 copy pairs;
// fn_1_23A1AC returns the entry-list end pointer.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_rodata_17AF8;
extern float lbl_1_rodata_17B14;
extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_341F0[];
extern char lbl_1_data_34214[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_239BF8(void* arg0, s16 arg1);
void fn_1_239D04(void* arg0, void* unused, void* pair);
void fn_1_239D38(void* arg0, void* pair);
void fn_1_23A184(void* dst, void* src);
void fn_1_23A198(void* dst, void* src);
u32 fn_1_23A1AC(void* arg0);
void* fn_1_23A1C0(void* arg0);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_2A6B1C(void* self, int one);
void fn_1_23A420(void* obj, int zero);
f64 ceil(f64 x);
f64 floor(f64 x);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline f32 vecLen(f32 x, f32 y, f32 z) {
    f32 lenSq = z * z + (x * x + y * y);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17AF8) {
        len = sqrtApprox(lenSq);
    }
    return len;
}

static inline f32 fabsBits(f32 x) {
    u32 u = *(u32*)&x;
    u &= 0x7FFFFFFF;
    return *(f32*)&u;
}

extern "C" void* fn_1_239BF8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34214;
        if (arg0 + 0x1C != 0) {
            fn_1_23A420(arg0 + 0x1C, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_341F0;
        *(void**)(arg0 + 0) = lbl_1_data_33EE0;
        *(void**)(arg0 + 0) = lbl_1_data_33EC4;
        *(void**)(arg0 + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 8 != 0) {
            fn_1_2321F8(arg0 + 8, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x10);
        }
    }
    return arg0_;
}

extern "C" void fn_1_239D04(void* arg0, void* unused, void* pair_) {
    (void)unused;
    char* pair = (char*)pair_;
    s32 local[2];
    local[0] = *(s32*)(pair + 0);
    local[1] = *(s32*)(pair + 4);
    fn_1_239D38(arg0, local);
}

extern "C" void fn_1_239D38(void* arg0_, void* pair_);

extern "C" void fn_1_23A184(void* dst_, void* src_);

extern "C" void fn_1_23A198(void* dst_, void* src_);

extern "C" u32 fn_1_23A1AC(void* arg0_);
