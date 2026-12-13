// REL unit .text 0x22AAAC..0x22AD24: when the byte at
// lbl_1_bss_604D0 is not 1, take the tick count from arg1 slot +0x5C,
// call slot +0x64 on arg0, and if arg0+0x40 is set, wrap the elapsed
// seconds (minus arg0+0x48) into arg0->unk44/unk3C bounds over the
// arg0+0x20 list items (single-item fast path vs per-item phase
// offsets), then fn_800FF100(arg1, arg0).

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef long long s64;
typedef float f32;
typedef double f64;

extern u8 lbl_1_bss_604D0;
extern float lbl_1_rodata_179D8;
extern float lbl_1_rodata_179DC;
extern float lbl_1_rodata_179E0;

extern "C" {
void fn_800FF100(void* a, void* b);
f32 __cvt_sll_flt(s64 v);
}

extern "C" void fn_1_22AAAC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (lbl_1_bss_604D0 == 1) {
        return;
    }
    u64 ticks = ((u64 (**)(void*))*(void**)arg1)[0x5C / 4](arg1);
    ((void (**)(void*, int, int))*(void**)arg0_)[0x64 / 4](arg0_, 0xC, 0);
    if (*(u8*)(arg0 + 0x40) == 0) {
        return;
    }
    char* list = *(char**)(arg0 + 0x20);
    f32 secs = (f32)(__cvt_sll_flt((s64)ticks) / (f64)lbl_1_rodata_179D8);
    f32 delta = secs - *(f32*)(arg0 + 0x48);
    if (*(s32*)(list + 8) == 1) {
        void** items = *(void***)(list + 0x10);
        void* first = items[0];
        f32 thresh = *(f32*)(arg0 + 0x44);
        f32 result;
        if (lbl_1_rodata_179DC == thresh) {
            f32 period = *(f32*)(arg0 + 0x3C);
            result = delta - period * (f32)(s32)(delta / period);
        } else if (delta > thresh) {
            result = delta - thresh;
        } else {
            f32 period = *(f32*)(arg0 + 0x3C);
            result = delta - period * (f32)(s32)(delta / period);
        }
        *(f32*)((char*)first + 0x28) = result;
    } else {
        f32 period = *(f32*)(arg0 + 0x3C);
        if (*(u8*)(arg0 + 0x4C) == 0 && delta < period) {
            delta = delta - 2.0f * period;
        } else if (lbl_1_rodata_179DC == *(f32*)(arg0 + 0x44)) {
            f32 period2 = lbl_1_rodata_179E0 * period;
            delta = delta - period2 * (f32)(s32)(delta / period2);
            if (delta >= period) {
                delta = delta - period2;
            }
        } else if (delta > *(f32*)(arg0 + 0x44)) {
            delta = delta - (-(2.0f * period) + *(f32*)(arg0 + 0x44));
        } else {
            f32 period2 = lbl_1_rodata_179E0 * period;
            delta = delta - period2 * (f32)(s32)(delta / period2);
            if (delta >= period) {
                delta = delta - period2;
            }
        }
        s32 count = *(s32*)(list + 8);
        void** items = *(void***)(list + 0x10);
        s32 c = 0;
        for (s32 i = 0; i < count; i++) {
            *(f32*)((char*)items[i] + 0x28) = delta - period * (f32)c;
            c += 2;
        }
    }
    fn_800FF100(arg1, arg0_);
}
