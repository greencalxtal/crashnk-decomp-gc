// REL unit .text 0x260A00..0x260F80 region: fn_1_260A00
// spring projection (transforms via fn_1_2F1DAC,
// normalized delta, fn_1_290968 retransforms, clamped
// impulse accumulation into both bodies with slot+0x1C
// wakeups); fn_1_260FB0 unlink helper; small accessors
// fn_1_260F80/fn_1_260F98.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern float lbl_1_bss_68C50[];

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef void (*Slot111Fn)(void* self, int one, int one2);
typedef void (*SlotCFn)(void* self);

extern "C" {
void fn_1_260A00(void* arg0);
s32 fn_1_260F80(void* arg0);
void* fn_1_260F98(void* arg0, s32 arg1);
s32 fn_1_260FB0(void* arg0, void* arg1, void* arg2, s32 arg3);
void fn_1_2F1DAC(void* out, void* transform, void* point);
void fn_1_290968(void* out, void* transform, void* point);
u32* fn_1_97CE0(void* self, u32* elem);
void fn_1_2A6B1C(void* self, int one);
}

extern "C" void fn_1_260A00(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if (*(f32*)(arg0 + 0x54) != 0.0f) {
        f32 local70[4];
        f32 local60[4];
        f32 local90[4];
        f32 local80[4];
        fn_1_2F1DAC(local70, *(char**)(arg0 + 0x1C) + 0xE0, arg0 + 0x30);
        local90[0] = local70[0];
        local90[1] = local70[1];
        local90[2] = local70[2];
        local90[3] = local70[3];
        void* body2 = *(void**)(arg0 + 0x20);
        if (body2 != 0) {
            fn_1_2F1DAC(local60, (char*)body2 + 0xE0, arg0 + 0x40);
            local80[0] = local60[0];
            local80[1] = local60[1];
            local80[2] = local60[2];
            local80[3] = local60[3];
        } else {
            local80[0] = *(f32*)(arg0 + 0x40);
            local80[1] = *(f32*)(arg0 + 0x44);
            local80[2] = *(f32*)(arg0 + 0x48);
            local80[3] = *(f32*)(arg0 + 0x4C);
        }
        f32 dy = local80[1] - local90[1];
        f32 dx = local80[0] - local90[0];
        f32 dz = local80[2] - local90[2];
        f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
        f32 len = len2;
        if (len2 > 0.0f) {
            len = sqrtApprox(len2);
        } else if (!(len2 >= 0.0f)) {
            len = __float_nan;
        }
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
            dz *= inv;
        } else {
            len = 0.0f;
        }
        if (len != 0.0f) {
            f32 local50[4];
            fn_1_290968(local50, *(void**)(arg0 + 0x1C), local90);
            f32 v0, v1, v2;
            if (*(void**)(arg0 + 0x20) != 0) {
                f32 local40[4];
                fn_1_290968(local40, *(void**)(arg0 + 0x20), local80);
                v0 = local40[0];
                v1 = local40[1];
                v2 = local40[2];
            } else {
                v0 = lbl_1_bss_68C50[0];
                v1 = lbl_1_bss_68C50[1];
                v2 = lbl_1_bss_68C50[2];
            }
            if ((*(u8*)(arg0 + 0x5C) != 0 || !(len < *(f32*)(arg0 + 0x50))) &&
                (*(u8*)(arg0 + 0x5D) != 0 || !(len > *(f32*)(arg0 + 0x50)))) {
                f32 t = -((*(f32*)(arg0 + 0x58) *
                             (((local50[2] - v2) * dz) +
                              (((local50[0] - v0) * dx) +
                               ((local50[1] - v1) * dy)))) -
                            (*(f32*)(arg0 + 0x54) * (len - *(f32*)(arg0 + 0x50))));
                *(f32*)(arg0 + 0x60) = t * dx;
                *(f32*)(arg0 + 0x64) = t * dy;
                *(f32*)(arg0 + 0x68) = t * dz;
                f32 ambient;
                *(f32*)(arg0 + 0x6C) = ambient;
                char* body1 = *(char**)(arg0 + 0x1C);
                u8 flags1 = *(u8*)(body1 + 0x18);
                if ((((flags1 << 26) & 0xC0000000u) >> 31) == 0 &&
                    (((flags1 << 24) & 0xC0000000u) >> 31) == 0) {
                    if ((((flags1 << 25) & 0xC0000000u) >> 31) == 0) {
                        ((Slot111Fn*)(*(char**)body1))[7](body1, 1, 1);
                    }
                    *(f32*)(body1 + 0x80) =
                        *(f32*)(body1 + 0x80) + *(f32*)(arg0 + 0x60);
                    *(f32*)(body1 + 0x84) =
                        *(f32*)(body1 + 0x84) + *(f32*)(arg0 + 0x64);
                    *(f32*)(body1 + 0x88) =
                        *(f32*)(body1 + 0x88) + *(f32*)(arg0 + 0x68);
                    f32 ex = local90[2] - *(f32*)(body1 + 0x38);
                    f32 ey = local90[1] - *(f32*)(body1 + 0x34);
                    f32 ez = local90[0] - *(f32*)(body1 + 0x30);
                    *(f32*)(body1 + 0x90) =
                        *(f32*)(body1 + 0x90) +
                        ((ey * *(f32*)(arg0 + 0x68)) -
                         (ex * *(f32*)(arg0 + 0x64)));
                    *(f32*)(body1 + 0x94) =
                        *(f32*)(body1 + 0x94) +
                        ((ex * *(f32*)(arg0 + 0x60)) -
                         (ez * *(f32*)(arg0 + 0x68)));
                    *(f32*)(body1 + 0x98) =
                        *(f32*)(body1 + 0x98) +
                        ((ez * *(f32*)(arg0 + 0x64)) -
                         (ey * *(f32*)(arg0 + 0x60)));
                }
                void* body2b = *(void**)(arg0 + 0x20);
                if (body2b != 0) {
                    char* body2c = (char*)body2b;
                    u8 flags2 = *(u8*)(body2c + 0x18);
                    if ((((flags2 << 26) & 0xC0000000u) >> 31) == 0 &&
                        (((flags2 << 24) & 0xC0000000u) >> 31) == 0) {
                        if ((((flags2 << 25) & 0xC0000000u) >> 31) == 0) {
                            ((Slot111Fn*)(*(char**)body2c))[7](body2c, 1, 1);
                        }
                        f32 nx = -1.0f * *(f32*)(arg0 + 0x60);
                        f32 ny = -1.0f * *(f32*)(arg0 + 0x64);
                        f32 nz = -1.0f * *(f32*)(arg0 + 0x68);
                        *(f32*)(body2c + 0x80) =
                            *(f32*)(body2c + 0x80) + nx;
                        *(f32*)(body2c + 0x84) =
                            *(f32*)(body2c + 0x84) + ny;
                        *(f32*)(body2c + 0x88) =
                            *(f32*)(body2c + 0x88) + nz;
                        f32 fx = local80[2] - *(f32*)(body2c + 0x38);
                        f32 fy = local80[1] - *(f32*)(body2c + 0x34);
                        f32 fz = local80[0] - *(f32*)(body2c + 0x30);
                        *(f32*)(body2c + 0x90) =
                            *(f32*)(body2c + 0x90) +
                            ((fy * nz) - (fx * ny));
                        *(f32*)(body2c + 0x94) =
                            *(f32*)(body2c + 0x94) +
                            ((fx * nx) - (fz * nz));
                        *(f32*)(body2c + 0x98) =
                            *(f32*)(body2c + 0x98) +
                            ((fz * ny) - (fy * nx));
                    }
                }
            }
        }
    }
}

extern "C" s32 fn_1_260F80(void* arg0_) {
    char* arg0 = (char*)arg0_;
    return (*(void**)(arg0 + 0x20) != 0) + 1;
}

extern "C" void* fn_1_260F98(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 != 0) {
        return *(void**)(arg0 + 0x20);
    }
    return *(void**)(arg0 + 0x1C);
}

extern "C" s32 fn_1_260FB0(void* arg0_, void* arg1, void* arg2, s32 arg3) {
    char* arg0 = (char*)arg0_;
    if (arg3 == 1) {
        char* body1 = *(char**)(arg0 + 0x1C);
        u32* entry = *(u32**)(body1 + 0x10);
        u32* end1 = entry + *(s32*)(body1 + 0xC) * 2;
        while (entry < end1) {
            if (*entry == (u32)arg0_) {
                entry = fn_1_97CE0(body1 + 8, entry);
            } else {
                entry += 2;
            }
        }
        char* body2 = *(char**)(arg0 + 0x20);
        if (body2 != 0) {
            u32* entry2 = *(u32**)(body2 + 0x10);
            u32* end2 = entry2 + *(s32*)(body2 + 0xC) * 2;
            while (entry2 < end2) {
                if (*entry2 == (u32)arg0_) {
                    entry2 = fn_1_97CE0(body2 + 8, entry2);
                } else {
                    entry2 += 2;
                }
            }
        }
        ((SlotCFn*)(*(char**)arg0_))[3](arg0_);
        fn_1_2A6B1C(arg0_, 1);
        *(void**)(arg0 + 0x20) = 0;
        *(void**)(arg0 + 0x1C) = 0;
    }
    return 0;
}
