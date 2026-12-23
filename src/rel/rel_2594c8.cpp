// REL unit .text 0x2594C8..0x259D10: fn_1_2594C8 and
// fn_1_259634 spring ctors (fn_1_2348C8 base, stamp
// lbl_1_data_35700, fn_80007024 array at +0x30,
// vec4 fields from arg1/arg2(/arg3/arg4) and
// lbl_1_bss_68C50, fn_1_2A6C20-gated fn_1_231E50
// appends); fn_1_2597D4 spring solver (flag-byte
// gated slot-7 wakeups, 151x delta via magic
// int-to-double, fn_1_2F1DAC transforms, cross-term
// torque accumulation, fn_1_2909D8 impulses);
// fn_1_259CE8 body count.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan; // (unused; kept for parity with siblings)
extern char lbl_1_data_35700[];
extern f32 lbl_1_bss_68C50[];
extern f32 lbl_1_rodata_19D4C;

typedef void (*Slot7Fn)(void* self, int one, int one2);

extern "C" {
void fn_1_2493F0(void);
void* fn_1_2594C8(void* arg0, void* arg1, void* arg2, void* arg3,
                  f32 farg0, f32 farg1);
void* fn_1_259634(void* arg0, void* arg1, void* arg2, void* arg3,
                  void* arg4, f32 farg0, f32 farg1);
void fn_1_2597D4(void* arg0, void* arg1, void* arg2);
s32 fn_1_259CE8(void* arg0);
void fn_1_2348C8(void* self);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* end, int one, void** item);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2909D8(void* self, void* rodata, f32 f1, f32 f2, f32 f3, f32 f4,
                 f32 f5, f32 f6, f32 f7, f32 f8, f32 f9, f32 f10,
                 f32 f11, f32 f12, f32 f13);
}

extern "C" void* fn_1_2594C8(void* arg0_, void* arg1_, void* arg2_,
                             void* arg3_, f32 farg0, f32 farg1) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    fn_1_2348C8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35700;
    fn_80007024(arg0 + 0x30, (void*)&fn_1_2493F0, 0, 0x10, 2);
    *(f32*)(arg0 + 0x50) = farg0;
    *(f32*)(arg0 + 0x54) = farg1;
    *(void**)(arg0 + 0x1C) = arg2_;
    *(s32*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg3 + 0);
    *(f32*)(arg0 + 0x34) = *(f32*)(arg3 + 4);
    *(f32*)(arg0 + 0x38) = *(f32*)(arg3 + 8);
    *(f32*)(arg0 + 0x3C) = *(f32*)(arg3 + 0xC);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg1 + 0);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg1 + 4);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg1 + 8);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg1 + 0xC);
    *(f32*)(arg0 + 0x60) = lbl_1_bss_68C50[0];
    *(f32*)(arg0 + 0x64) = lbl_1_bss_68C50[1];
    *(f32*)(arg0 + 0x68) = lbl_1_bss_68C50[2];
    *(f32*)(arg0 + 0x6C) = lbl_1_bss_68C50[3];
    if (fn_1_2A6C20(arg2_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg2 + 8,
                    *(char**)(arg2 + 0x10) + *(s32*)(arg2 + 0xC) * 8, 1,
                    pair);
    }
    return arg0_;
}

extern "C" void* fn_1_259634(void* arg0_, void* arg1_, void* arg2_,
                             void* arg3_, void* arg4_, f32 farg0,
                             f32 farg1) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    char* arg4 = (char*)arg4_;
    fn_1_2348C8(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35700;
    fn_80007024(arg0 + 0x30, (void*)&fn_1_2493F0, 0, 0x10, 2);
    *(f32*)(arg0 + 0x50) = farg0;
    *(f32*)(arg0 + 0x54) = farg1;
    *(f32*)(arg0 + 0x60) = lbl_1_bss_68C50[0];
    *(f32*)(arg0 + 0x64) = lbl_1_bss_68C50[1];
    *(f32*)(arg0 + 0x68) = lbl_1_bss_68C50[2];
    *(f32*)(arg0 + 0x6C) = lbl_1_bss_68C50[3];
    *(void**)(arg0 + 0x1C) = arg1_;
    *(void**)(arg0 + 0x20) = arg3_;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg2 + 0);
    *(f32*)(arg0 + 0x34) = *(f32*)(arg2 + 4);
    *(f32*)(arg0 + 0x38) = *(f32*)(arg2 + 8);
    *(f32*)(arg0 + 0x3C) = *(f32*)(arg2 + 0xC);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg4 + 0);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg4 + 4);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg4 + 8);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg4 + 0xC);
    if (fn_1_2A6C20(arg1_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0xC) * 8, 1,
                    pair);
    }
    if (fn_1_2A6C20(arg3_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg3 + 8,
                    *(char**)(arg3 + 0x10) + *(s32*)(arg3 + 0xC) * 8, 1,
                    pair);
    }
    return arg0_;
}

extern "C" void fn_1_2597D4(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* body2 = *(char**)(arg0 + 0x20);
    char* body1 = *(char**)(arg0 + 0x1C);
    s32 flagB = 1;
    u32 flagA = (*(u8*)(body1 + 0x18) & 0x20) != 0;
    if (body2 != 0 && (*(u8*)(body2 + 0x18) & 0x20) == 0) {
        flagB = 0;
    }
    *(f32*)(arg0 + 0x60) = lbl_1_bss_68C50[0];
    *(f32*)(arg0 + 0x64) = lbl_1_bss_68C50[1];
    *(f32*)(arg0 + 0x68) = lbl_1_bss_68C50[2];
    *(f32*)(arg0 + 0x6C) = lbl_1_bss_68C50[3];
    if (flagA == 0 && flagB == 0) {
        return;
    }
    if (flagA == 0) {
        ((Slot7Fn*)(*(char**)body1))[7](body1, 1, 1);
    }
    if (flagB == 0) {
        ((Slot7Fn*)(*(char**)body2))[7](body2, 1, 1);
    }
    s32 int58 = *(s32*)(arg1 + 0x58);
    f32 f5C = *(f32*)(arg1 + 0x5C);
    s32 local10 = int58;
    f32 local14 = f5C;
    (void)local10;
    (void)local14;
    f32 fdiff = *(f32*)(arg2 + 4) - f5C;
    f32 temp24 = 151.0f *
                 (f32)((f64)(*(s32*)(arg2 + 0) - int58) + (f64)fdiff);
    f32 local60[4];
    fn_1_2F1DAC(local60, body1 + 0xE0, arg0 + 0x30);
    f32 t60x = local60[0];
    f32 t60y = local60[1];
    f32 t60z = local60[2];
    f32 var28, var27, var26;
    f32 var5, var9, var10;
    body2 = *(char**)(arg0 + 0x20);
    if (body2 != 0) {
        f32 local50[4];
        fn_1_2F1DAC(local50, body2 + 0xE0, arg0 + 0x40);
        var28 = local50[0];
        var27 = local50[1];
        var26 = local50[2];
        var5 = *(f32*)(body2 + 0x60);
        var9 = *(f32*)(body2 + 0x64);
        var10 = *(f32*)(body2 + 0x68);
    } else {
        var28 = *(f32*)(arg0 + 0x40);
        var27 = *(f32*)(arg0 + 0x44);
        var26 = *(f32*)(arg0 + 0x48);
        var5 = lbl_1_bss_68C50[0];
        var9 = lbl_1_bss_68C50[1];
        var10 = lbl_1_bss_68C50[2];
    }
    f32 ambient;
    f32 tf7 = temp24 * *(f32*)(arg0 + 0x54);
    f32 tf8 = temp24 * *(f32*)(arg0 + 0x50);
    f32 tf3 = tf8 * (t60x - var28);
    f32 tf2 = tf8 * (t60y - var27);
    f32 tf12 = tf8 * (t60z - var26);
    *(f32*)(arg0 + 0x60) = tf3 + (tf7 * (*(f32*)(body1 + 0x60) - var5));
    *(f32*)(arg0 + 0x64) = tf2 + (tf7 * (*(f32*)(body1 + 0x64) - var9));
    *(f32*)(arg0 + 0x68) = tf12 + (tf7 * (*(f32*)(body1 + 0x68) - var10));
    *(f32*)(arg0 + 0x6C) = ambient;
    if ((*(u8*)(body1 + 0x18) & 0x50) == 0) {
        f32 imp = *(f32*)(body1 + 0xA4);
        f32 n0 = -*(f32*)(arg0 + 0x60);
        f32 n1 = -*(f32*)(arg0 + 0x64);
        f32 n2 = -*(f32*)(arg0 + 0x68);
        *(f32*)(body1 + 0x60) = *(f32*)(body1 + 0x60) + (imp * n0);
        *(f32*)(body1 + 0x64) = *(f32*)(body1 + 0x64) + (imp * n1);
        *(f32*)(body1 + 0x68) = *(f32*)(body1 + 0x68) + (imp * n2);
        f32 d12 = t60x - *(f32*)(body1 + 0x30);
        f32 d25 = t60z - *(f32*)(body1 + 0x38);
        f32 d13 = t60y - *(f32*)(body1 + 0x34);
        f32 c30 = (d25 * n0) - (d12 * n2);
        f32 c29 = (d13 * n2) - (d25 * n1);
        f32 c31 = (d12 * n1) - (d13 * n0);
        f32 m130 = *(f32*)(body1 + 0x130);
        f32 m134 = *(f32*)(body1 + 0x134);
        f32 m138 = *(f32*)(body1 + 0x138);
        f32 m140 = *(f32*)(body1 + 0x140);
        f32 m144 = *(f32*)(body1 + 0x144);
        f32 m148 = *(f32*)(body1 + 0x148);
        f32 m120 = *(f32*)(body1 + 0x120);
        f32 m124 = *(f32*)(body1 + 0x124);
        f32 m128 = *(f32*)(body1 + 0x128);
        f32 tA0 = (m124 * c29) + (m134 * c30);
        f32 tA4 = (m144 * c31) + tA0;
        f32 tA8 = (m148 * c31) + ((m128 * c29) + (m138 * c30));
        f32 orig70_1 = *(f32*)(body1 + 0x70);
        *(f32*)(body1 + 0x70) =
            orig70_1 + ((m140 * c31) + ((m120 * c29) + (m130 * c30)));
        *(f32*)(body1 + 0x74) = *(f32*)(body1 + 0x74) + tA4;
        *(f32*)(body1 + 0x78) = *(f32*)(body1 + 0x78) + tA8;
        f32 loc30 = d12;
        f32 loc34 = d13;
        f32 loc38 = d25;
        (void)loc30;
        (void)loc34;
        (void)loc38;
        fn_1_2909D8(body1, &lbl_1_rodata_19D4C, lbl_1_rodata_19D4C, tA8,
                    tA4, m148, tA0, m140, orig70_1, m138,
                    m134 * c30, m124, m144, d12, d13);
    }
    if (body2 != 0) {
        if ((*(u8*)(body2 + 0x18) & 0x50) == 0) {
            f32 imp2 = *(f32*)(body2 + 0xA4);
            *(f32*)(body2 + 0x60) =
                *(f32*)(body2 + 0x60) + (imp2 * *(f32*)(arg0 + 0x60));
            *(f32*)(body2 + 0x64) =
                *(f32*)(body2 + 0x64) + (imp2 * *(f32*)(arg0 + 0x64));
            *(f32*)(body2 + 0x68) =
                *(f32*)(body2 + 0x68) + (imp2 * *(f32*)(arg0 + 0x68));
            f32 e8 = var28 - *(f32*)(body2 + 0x30);
            f32 e9 = var27 - *(f32*)(body2 + 0x34);
            f32 e10 = var26 - *(f32*)(body2 + 0x38);
            f32 s60 = *(f32*)(arg0 + 0x60);
            f32 s64 = *(f32*)(arg0 + 0x64);
            f32 s68 = *(f32*)(arg0 + 0x68);
            f32 x12 = (e10 * s68) - (e8 * s60);
            f32 x11 = (e9 * s68) - (e10 * s64);
            f32 x13 = (e8 * s64) - (e9 * s60);
            f32 n120 = *(f32*)(body2 + 0x120);
            f32 n124 = *(f32*)(body2 + 0x124);
            f32 n128 = *(f32*)(body2 + 0x128);
            f32 n130 = *(f32*)(body2 + 0x130);
            f32 n134 = *(f32*)(body2 + 0x134);
            f32 n138 = *(f32*)(body2 + 0x138);
            f32 n140 = *(f32*)(body2 + 0x140);
            f32 n144 = *(f32*)(body2 + 0x144);
            f32 n148 = *(f32*)(body2 + 0x148);
            f32 tB0 = (n124 * x11) + (n134 * x12);
            f32 tB4 = (n144 * x13) + tB0;
            f32 tB8 = (n148 * x13) + ((n128 * x11) + (n138 * x12));
            f32 orig70_2 = *(f32*)(body2 + 0x70);
            *(f32*)(body2 + 0x70) =
                orig70_2 + ((n140 * x13) + ((n120 * x11) + (n130 * x12)));
            *(f32*)(body2 + 0x74) = *(f32*)(body2 + 0x74) + tB4;
            *(f32*)(body2 + 0x78) = *(f32*)(body2 + 0x78) + tB8;
            f32 loc20 = e8;
            f32 loc24 = e9;
            f32 loc28 = e10;
            (void)loc20;
            (void)loc24;
            (void)loc28;
            fn_1_2909D8(body2, &lbl_1_rodata_19D4C, lbl_1_rodata_19D4C, tB8,
                        tB4, n148, tB0, n140, orig70_2, n138,
                        n134 * x12, n124, n144, x12, x13);
        }
    }
}

extern "C" s32 fn_1_259CE8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 result = 0;
    if (*(void**)(arg0 + 0x1C) != 0) {
        result = 1;
    }
    if (*(void**)(arg0 + 0x20) != 0) {
        result += 1;
    }
    return result;
}
