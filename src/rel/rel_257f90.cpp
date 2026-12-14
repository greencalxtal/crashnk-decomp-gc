// REL unit .text 0x257F90..0x2589B8: fn_1_257F90 and
// fn_1_258098 spring ctors (fn_1_2348C8 base, stamp
// lbl_1_data_35500, vec4 fields, fn_1_2A6C20-gated
// fn_1_231E50 appends); fn_1_2581F8 spring solver
// (flag-byte gated slot-7 wakeups, 200x magic-int
// delta, fn_1_257654/fn_1_257CD4 transforms with
// ambient params, cross torque, fn_1_2909D8
// impulses); fn_1_258798 body count; fn_1_2587B0
// body getter; fn_1_2587C8 unlink (fn_1_97CE0
// erases, slot-3 call, fn_1_2A6B1C, null bodies);
// fn_1_2588C4/fn_1_258954 exception dtors.

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern char lbl_1_data_35500[];
extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern f32 lbl_1_rodata_19C38;

static inline f32 fabsf(f32 x) { return __fabsf(x); }

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef void (*Slot7Fn)(void* self, int one, int one2);
typedef void (*Slot3Fn)(void* self);

extern "C" {
void fn_1_2493F0(void);
void* fn_1_257F90(void* arg0, void* arg1, void* arg2, f32 farg0,
                  f32 farg1);
void* fn_1_258098(void* arg0, void* arg1, void* arg2, void* arg3,
                  f32 farg0, f32 farg1);
void fn_1_2581F8(void* arg0, void* arg1, void* arg2);
s32 fn_1_258798(void* arg0);
void* fn_1_2587B0(void* arg0, s32 arg1);
s32 fn_1_2587C8(void* arg0, void* a, void* b, s32 arg3);
void* fn_1_2588C4(void* arg0, s16 arg1);
void* fn_1_258954(void* arg0, s16 arg1);
void fn_1_2348C8(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* end, int one, void** item);
void fn_1_2A6B1C(void* self, int one);
u32* fn_1_97CE0(void* self, u32* elem);
f64 fn_80082188(f32 x);
void fn_1_257654(void* out, void* a, void* b, f32 ambient);
void fn_1_257CD4(void* out, void* b, void* a, f32 ambient);
void fn_1_2909D8(void* self, void* ignored, f32 scale);
void fn_1_258A30(void* self, s32 minus1);
void fn_80006E00(void* self);
}

extern "C" void* fn_1_257F90(void* arg0_, void* arg1_, void* arg2_,
                             f32 farg0, f32 farg1) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    fn_1_2348C8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35500;
    *(void**)(arg0 + 0x1C) = arg1_;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg2 + 0);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg2 + 0x10);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg2 + 0x14);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg2 + 0x18);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg2 + 0x1C);
    *(f32*)(arg0 + 0x50) = farg0;
    *(f32*)(arg0 + 0x54) = farg1;
    *(s32*)(arg0 + 0x20) = 0;
    if (fn_1_2A6C20(arg1_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8, 1,
                    pair);
    }
    return arg0_;
}

extern "C" void* fn_1_258098(void* arg0_, void* arg1_, void* arg2_,
                             void* arg3_, f32 farg0, f32 farg1) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg3 = (char*)arg3_;
    fn_1_2348C8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35500;
    *(void**)(arg0 + 0x1C) = arg1_;
    *(void**)(arg0 + 0x20) = arg2_;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg3 + 0);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg3 + 0x10);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg3 + 0x14);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg3 + 0x18);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg3 + 0x1C);
    *(f32*)(arg0 + 0x50) = farg0;
    *(f32*)(arg0 + 0x54) = farg1;
    if (fn_1_2A6C20(arg1_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8, 1,
                    pair);
    }
    if (fn_1_2A6C20(arg2_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50((char*)arg2_ + 8,
                    *(char**)((char*)arg2_ + 0x10) +
                        *(s32*)((char*)arg2_ + 0xC) * 8,
                    1, pair);
    }
    return arg0_;
}

extern "C" void fn_1_2581F8(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* body1 = *(char**)(arg0 + 0x1C);
    u32 flagA = (*(u8*)(body1 + 0x18) & 0x20) != 0;
    if (flagA == 0) {
        char* body2get = *(char**)(arg0 + 0x20);
        if (body2get == 0) {
            return;
        }
        if ((*(u8*)(body2get + 0x18) & 0x20) == 0) {
            return;
        }
    }
    if (flagA == 0) {
        ((Slot7Fn*)(*(char**)body1))[7](body1, 1, 1);
    }
    char* body2 = *(char**)(arg0 + 0x20);
    if (body2 != 0 && (*(u8*)(body2 + 0x18) & 0x70) == 0) {
        ((Slot7Fn*)(*(char**)body2))[7](body2, 1, 1);
    }
    s32 int58 = *(s32*)(arg1 + 0x58);
    f32 f5C = *(f32*)(arg1 + 0x5C);
    s32 local10 = int58;
    f32 local14 = f5C;
    (void)local10;
    (void)local14;
    f32 fdiff = *(f32*)(arg2 + 4) - f5C;
    s32 intdiff = *(s32*)(arg2 + 0) - int58;
    f32 temp24 = 200.0f * (f32)((f64)intdiff + (f64)fdiff);
    f32 ambient257 = (f32)(f64)intdiff;
    f32 var31, var30, var29, var28;
    f32 var27, var26, var25;
    if (body2 != 0) {
        f32 local70[12];
        fn_1_257654(local70, body2 + 0x40, arg0 + 0x30, ambient257);
        f32 local90[12];
        fn_1_257CD4(local90, body1 + 0x40, local70, ambient257);
        var27 = *(f32*)(body1 + 0x70) - *(f32*)(body2 + 0x70);
        var26 = *(f32*)(body1 + 0x74) - *(f32*)(body2 + 0x74);
        var25 = *(f32*)(body1 + 0x78) - *(f32*)(body2 + 0x78);
        var31 = local90[0];
        var30 = local90[4];
        var29 = local90[5];
        var28 = local90[6];
    } else {
        f32 local50[12];
        fn_1_257CD4(local50, body1 + 0x40, arg0 + 0x30, ambient257);
        var31 = local50[0];
        var30 = local50[4];
        var29 = local50[5];
        var28 = local50[6];
        var27 = *(f32*)(body1 + 0x70);
        var26 = *(f32*)(body1 + 0x74);
        var25 = *(f32*)(body1 + 0x78);
    }
    f32 vec[3];
    f32 tempF0;
    {
        f32 ax = var31 > 0.0f ? var31 : -var31;
        tempF0 = (f32)fn_80082188(ax) * 2.0f;
    }
    if (fabsf(tempF0) > 0.001f) {
        f32 v5 = -((var31 * var31) - 1.0f);
        f32 len = v5;
        if (v5 > 0.0f) {
            len = sqrtApprox(v5);
        } else if (v5 < 0.0f) {
            len = __float_nan;
        } else if (!(v5 >= 0.0f)) {
            len = __float_nan;
        }
        if (var31 < 0.0f) {
            len = -len;
        }
        f32 inv = 1.0f / len;
        vec[0] = tempF0 * (inv * var30);
        vec[1] = tempF0 * (inv * var29);
        vec[2] = tempF0 * (inv * var28);
    } else {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
    }
    f32 tf24b = temp24 * *(f32*)(arg0 + 0x54);
    f32 tf24a = temp24 * *(f32*)(arg0 + 0x50);
    f32 accX = tf24a * vec[0];
    f32 accY = tf24a * vec[1];
    f32 accZ = tf24a * vec[2];
    f32 res26 = accY + (tf24b * var26);
    f32 res25 = accX + (tf24b * var27);
    f32 res27 = accZ + (tf24b * var25);
    *(f32*)(arg0 + 0x60) = res25;
    *(f32*)(arg0 + 0x64) = res26;
    *(f32*)(arg0 + 0x68) = res27;
    f32 ambient;
    *(f32*)(arg0 + 0x6C) = ambient;
    u8 byte1 = *(u8*)(body1 + 0x18);
    if ((byte1 & 0x50) == 0) {
        f32 n0 = -res25;
        f32 n1 = -res26;
        f32 n2 = -res27;
        f32 a0 = *(f32*)(body1 + 0x130) * n1;
        a0 += *(f32*)(body1 + 0x120) * n0;
        a0 += *(f32*)(body1 + 0x140) * n2;
        *(f32*)(body1 + 0x70) = *(f32*)(body1 + 0x70) + a0;
        f32 a1 = *(f32*)(body1 + 0x124) * n0 +
                 *(f32*)(body1 + 0x134) * n1;
        f32 a2 = *(f32*)(body1 + 0x128) * n0 +
                 *(f32*)(body1 + 0x138) * n1;
        *(f32*)(body1 + 0x74) =
            *(f32*)(body1 + 0x74) +
            ((*(f32*)(body1 + 0x144) * n2) + a1);
        *(f32*)(body1 + 0x78) =
            *(f32*)(body1 + 0x78) +
            ((*(f32*)(body1 + 0x148) * n2) + a2);
        fn_1_2909D8(body1, (void*)(u32)byte1, lbl_1_rodata_19C38);
    }
    if (body2 != 0) {
        u8 byte2 = *(u8*)(body2 + 0x18);
        if ((byte2 & 0x50) == 0) {
            f32 b0 = *(f32*)(body2 + 0x130) * res26;
            b0 += *(f32*)(body2 + 0x120) * res25;
            b0 += *(f32*)(body2 + 0x140) * res27;
            *(f32*)(body2 + 0x70) = *(f32*)(body2 + 0x70) + b0;
            f32 b1 = *(f32*)(body2 + 0x124) * res25 +
                     *(f32*)(body2 + 0x134) * res26;
            f32 b2 = *(f32*)(body2 + 0x128) * res25 +
                     *(f32*)(body2 + 0x138) * res26;
            *(f32*)(body2 + 0x74) =
                *(f32*)(body2 + 0x74) +
                ((*(f32*)(body2 + 0x144) * res27) + b1);
            *(f32*)(body2 + 0x78) =
                *(f32*)(body2 + 0x78) +
                ((*(f32*)(body2 + 0x148) * res27) + b2);
            fn_1_2909D8(body2, &lbl_1_rodata_19C38, lbl_1_rodata_19C38);
        }
    }
    (void)ambient;
}

extern "C" s32 fn_1_258798(void* arg0_) {
    char* arg0 = (char*)arg0_;
    return (*(void**)(arg0 + 0x20) != 0) + 1;
}

extern "C" void* fn_1_2587B0(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg1 == 0) {
        return *(void**)(arg0 + 0x1C);
    }
    return *(void**)(arg0 + 0x20);
}

extern "C" s32 fn_1_2587C8(void* arg0_, void* a, void* b, s32 arg3) {
    char* arg0 = (char*)arg0_;
    (void)a;
    (void)b;
    if (arg3 == 1) {
        char* body1 = *(char**)(arg0 + 0x1C);
        u32* e = *(u32**)(body1 + 0x10);
        u32* eend = e + *(s32*)(body1 + 0xC) * 2;
        while (e < eend) {
            if (*e == (u32)arg0_) {
                e = fn_1_97CE0(body1 + 8, e);
            } else {
                e += 2;
            }
        }
        char* body2 = *(char**)(arg0 + 0x20);
        if (body2 != 0) {
            u32* e2 = *(u32**)(body2 + 0x10);
            u32* eend2 = e2 + *(s32*)(body2 + 0xC) * 2;
            while (e2 < eend2) {
                if (*e2 == (u32)arg0_) {
                    e2 = fn_1_97CE0(body2 + 8, e2);
                } else {
                    e2 += 2;
                }
            }
        }
        ((Slot3Fn*)(*(char**)arg0_))[3](arg0_);
        fn_1_2A6B1C(arg0_, 1);
        *(void**)(arg0 + 0x1C) = 0;
        *(void**)(arg0 + 0x20) = 0;
    }
    return 0;
}

extern "C" void* fn_1_2588C4(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35558;
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_35568;
            if (arg0 + 4 != 0) {
                fn_1_258A30(arg0 + 4, -1);
            }
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_35578;
            }
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_258954(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35568;
        if (arg0 + 4 != 0) {
            fn_1_258A30(arg0 + 4, -1);
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_35578;
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}
