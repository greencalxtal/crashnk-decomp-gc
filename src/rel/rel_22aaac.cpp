// REL unit .text 0x22AAAC..0x22AD24: fn_1_22AAAC. Reads a 64-bit value from
// the argument (vtable 0x5C), turns it into a float, reduces it modulo the
// step at self+0x3C with the bounds at self+0x44/0x48 and stores the result
// into the float slot +0x28 of the entries of self->0x20->0x10[]; then
// fn_800FF100. Equivalent: the fused multiply-subtracts are left to
// -fp_contract on. Rodata constants are the retail lbl_1_rodata_* words.
#include "rel/twins.h"

extern "C" {
float __cvt_sll_flt(long long v);
s32 fn_800FF100(void* arg, void* self);
extern u8 lbl_1_bss_604D0;
extern const float lbl_1_rodata_179D8;
extern const float lbl_1_rodata_179DC;
extern const float lbl_1_rodata_179E0;
}

#define FIELD(T, base, off) (*(T*)((char*)(base) + (off)))

typedef long long (*VtS64)(void* self);
typedef void (*VtU2)(void* self, u32 a, u32 b);

extern "C" void fn_1_22AAAC(void* self, void* arg) {
    if (lbl_1_bss_604D0 == 1) {
        return;
    }
    long long t = (*(VtS64*)((char*)(*(void**)arg) + 0x5C))(arg);
    (*(VtU2*)((char*)(*(void**)self) + 0x64))(self, 12, 0);
    if (FIELD(u8, self, 0x40) == 0) {
        return;
    }

    void* P = FIELD(void*, self, 0x20);
    if (FIELD(s32, P, 8) == 1) {
        void** arr = FIELD(void**, P, 0x10);
        void* dst = arr[0];
        float v = __cvt_sll_flt(t);
        float a = v / lbl_1_rodata_179D8;
        float b = FIELD(float, self, 0x48);
        float c = FIELD(float, self, 0x44);
        float d = a - b;
        if (lbl_1_rodata_179DC != c && !(d <= c)) {
            d = d - c;
        } else {
            float e = FIELD(float, self, 0x3C);
            int q = (int)(d / e);
            d = d - e * (float)q;
        }
        FIELD(float, dst, 0x28) = d;
        fn_800FF100(arg, self);
        return;
    }

    float v = __cvt_sll_flt(t);
    float a = v / lbl_1_rodata_179D8;
    float b = FIELD(float, self, 0x48);
    float d = a - b;
    bool stored = false;
    if (FIELD(u8, self, 0x4C) == 0) {
        float g = FIELD(float, self, 0x3C);
        if (!(d >= g)) {
            d = d - lbl_1_rodata_179E0 * g;
            stored = true;
        }
    }
    if (!stored) {
        float c = FIELD(float, self, 0x44);
        if (lbl_1_rodata_179DC != c && !(d <= c)) {
            float g = FIELD(float, self, 0x3C);
            float h = c - lbl_1_rodata_179E0 * g;
            d = d - h;
        } else {
            float g = FIELD(float, self, 0x3C);
            float f3 = lbl_1_rodata_179E0 * g;
            int q = (int)(d / f3);
            float r = d - f3 * (float)q;
            d = r;
            if (!(r >= g)) {
                d = r - f3;
            }
        }
    }
    for (s32 i = 0; i < FIELD(s32, FIELD(void*, self, 0x20), 8); ++i) {
        void* arrp = FIELD(void*, FIELD(void*, self, 0x20), 0x10);
        void* dst = FIELD(void*, arrp, 4 * i);
        float g = FIELD(float, self, 0x3C);
        FIELD(float, dst, 0x28) = d - g * (float)(2 * i);
    }
    fn_800FF100(arg, self);
}
