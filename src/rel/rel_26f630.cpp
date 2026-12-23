// Cut from the unit at 0x26E990: only .text 0x26F630..0x26F7E0; the rest of that
// range is owned by other units.
// REL unit .text 0x26E990..0x26F81C: fn_1_26E990
// vec4 copy (12 floats); fn_1_26E9F4 slot-15 gate
// dispatching to fn_1_26EA6C; fn_1_26EA6C contact
// solver (three candidate-list branches via
// fn_1_2B06A8/fn_1_284264/fn_1_272F44, per-triangle
// fn_1_280FF4 distance test, fn_1_26B18C gate,
// fn_1_274AA0 record appends, fn_1_26F550
// fallback); fn_1_26F550 fallback append;
// fn_1_26F630 vec3 fetch with ambient lane;
// fn_1_26F698 triple-vec copy; fn_1_26F6FC
// triangle fetch via fn_80007024 init.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan; // (unused)
extern f32 lbl_1_bss_68C50[];

extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline f32 fabsf(f32 x) { return __fabsf(x); }

typedef u32 (*Slot15Fn)(void* self);
typedef u8 (*UserFn)(void* a, void* b, int zero);

extern "C" {
void fn_1_2493F0(void);
void fn_1_26E990(void* arg0, void* arg1);
void fn_1_26E9F4(void* arg0, void** arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_26EA6C(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_26F550(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4);
void fn_1_26F630(f32* arg0, void* arg1);
void fn_1_26F698(void* arg0, f32* arg1, f32* arg2, f32* arg3);
void* fn_1_26F6FC(void* arg0, void* arg1, void* arg2);
void fn_1_236F64(void* ptr, s32 size, int align);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_267268(void* list, int minus1);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_26E7A4(void* out, void** pair, void* arg3);
void fn_1_26F81C(void* out, void* arg1);
void fn_1_272F44(void* a, u32 n, void* mat, void* list, f32 f);
s32 fn_1_273344(s32 n);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec);
f32 fn_1_280FF4(void* a, f32* b, void* c, u32* d, f32 e, f32 f, f32 g);
u8 fn_1_281338(void* out, void* item, void* points, u32* arg,
               void* list, void* mat);
u8 fn_1_281954(void* out, void* item, void* points, u32* arg,
               void* triangles, void** indices, void* mat);
void fn_1_282588(void* out, void* in, void* triangles, f32 f,
                 f32* vec);
void fn_1_284264(void* src, void* out320, void* list, void* arg);
void fn_1_28EE64(void* self);
void fn_1_2B06A8(void* out, u32 n, void* in130, void** indices,
                 void* tail, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
}

extern "C" void fn_1_26E990(void* arg0_, void* arg1_);

extern "C" void fn_1_26E9F4(void* arg0, void** arg1, void* arg2,
                            void* arg3, void* arg4, void* arg5);

extern "C" void fn_1_26F550(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_);

extern "C" void fn_1_26F630(f32* arg0, void* arg1_) {
    char* arg1 = (char*)arg1_;
    fn_1_28EE64(arg1_);
    arg0[0] = *(f32*)(arg1 + 0x174);
    arg0[1] = *(f32*)(arg1 + 0x178);
    arg0[2] = *(f32*)(arg1 + 0x17C);
    f32 ambient;
    arg0[3] = ambient;
}

extern "C" void fn_1_26F698(void* arg0_, f32* arg1, f32* arg2, f32* arg3) {
    char* arg0 = (char*)arg0_;
    for (s32 i = 0; i < 4; i++) {
        *(f32*)(arg0 + i * 4) = arg1[i];
        *(f32*)(arg0 + 0x10 + i * 4) = arg2[i];
        *(f32*)(arg0 + 0x20 + i * 4) = arg3[i];
    }
}

extern "C" void* fn_1_26F6FC(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    fn_80007024(arg0_, (void*)&fn_1_2493F0, 0, 0x10, 3);
    char* v0 = arg1 + ((*(u16*)(arg2 + 0) * 0x10) & 0xFFFF0);
    char* v1 = arg1 + ((*(u16*)(arg2 + 2) * 0x10) & 0xFFFF0);
    char* v2 = arg1 + ((*(u16*)(arg2 + 4) * 0x10) & 0xFFFF0);
    for (s32 i = 0; i < 4; i++) {
        *(f32*)(arg0 + i * 4) = *(f32*)(v0 + i * 4);
        *(f32*)(arg0 + 0x10 + i * 4) = *(f32*)(v1 + i * 4);
        *(f32*)(arg0 + 0x20 + i * 4) = *(f32*)(v2 + i * 4);
    }
    return arg0_;
}

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};

extern "C" void fn_1_26EA6C(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);
