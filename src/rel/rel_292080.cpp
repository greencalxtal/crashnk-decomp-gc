// REL unit .text 0x292080..0x2921D8 (Havok physics: body list helpers).
//
// fn_1_292080 calls fn_1_23A1C8(ctx, ctx.ptr8 + ctx.count4 * 4, 1, &elem) for
// every slot of the pointer array at +0x290 (count at +0x28C).
// fn_1_2920FC copies the 4-float block lbl_1_bss_68C50 into +0x60 and +0x70,
// clears the force and torque accumulators (+0x80, +0x90) and forwards the
// flag to fn_1_287D60 (retail leaves r4 untouched).
// fn_1_292180 calls fn_1_290C98(self, 0.0f).
// fn_1_2921A8 stores the byte at +0x58 of every element of the array.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_23A1C8(void* ctx, void* dst, s32 one, void* elem);
void fn_1_287D60(void* self, s8 flag);
void fn_1_290C98(void* self, f32 value);
}
extern f32 lbl_1_bss_68C50[4];

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" void fn_1_292080(void* self, void* ctx) {
    s32 n = A<s32>(self, 0x28C);
    void** base = A<void**>(self, 0x290);
    void** end = base + n;
    void** p = base;
    for (; p != end; p++)
        fn_1_23A1C8(ctx, A<u8*>(ctx, 8) + A<s32>(ctx, 4) * 4, 1, p);
}

extern "C" void fn_1_2920FC(void* self, s8 flag) {
    A<f32>(self, 0x60) = lbl_1_bss_68C50[0];
    A<f32>(self, 0x64) = lbl_1_bss_68C50[1];
    A<f32>(self, 0x68) = lbl_1_bss_68C50[2];
    A<f32>(self, 0x6C) = lbl_1_bss_68C50[3];
    A<f32>(self, 0x70) = lbl_1_bss_68C50[0];
    A<f32>(self, 0x74) = lbl_1_bss_68C50[1];
    A<f32>(self, 0x78) = lbl_1_bss_68C50[2];
    A<f32>(self, 0x7C) = lbl_1_bss_68C50[3];
    A<f32>(self, 0x88) = 0.0f;
    A<f32>(self, 0x84) = 0.0f;
    A<f32>(self, 0x80) = 0.0f;
    A<f32>(self, 0x98) = 0.0f;
    A<f32>(self, 0x94) = 0.0f;
    A<f32>(self, 0x90) = 0.0f;
    fn_1_287D60(self, flag);
}

extern "C" void fn_1_292180(void* self) { fn_1_290C98(self, 0.0f); }

extern "C" void fn_1_2921A8(void* self, s8 value) {
    for (s32 i = 0; i < A<s32>(self, 0x28C); i++) {
        void* e = A<void**>(self, 0x290)[i];
        A<s8>(e, 0x58) = value;
    }
}
