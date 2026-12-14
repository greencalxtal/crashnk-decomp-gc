// REL unit .text 0x26F81C..0x270D0C: fn_1_26F81C
// midpoint vec3; fn_1_26F884 gated contact test
// (fn_1_27F564 distance, callback fallback,
// fn_1_26B18C + fn_1_274AA0 append);
// fn_1_26FB9C segment-sphere test (fn_1_26CA0C
// setup, fn_1_27E8AC distance); fn_1_270020
// sphere-sphere test with fn_1_26CA0C fallback;
// fn_1_270648 record scan + pair appends;
// fn_1_27089C flag sweep; fn_1_270A18 wrapper;
// fn_1_270A54 recursive unlink.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan; // (unused)
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef u8 (*UserFn)(void* a, void* b, int zero);
typedef void (*Slot7Fn)(void* self, int one, int zero);
typedef void (*Slot10Fn)(void* self, void* arg);

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};
typedef u32 (*Slot15Fn)(void* self);

extern "C" {
void fn_1_26F81C(void* arg0, void* arg1);
void fn_1_26F884(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_26FB9C(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_270020(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_270648(void* arg0, void* arg1);
void fn_1_27089C(void* arg0, void* arg1);
void fn_1_270A18(void* arg0, void* arg1);
void fn_1_270A54(void* arg0, void* arg1);
void fn_1_236D24(void* ptr);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_262EAC(void* arg0, u8 arg1, u8 arg2);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, f32* vec, f32 f1,
               f32 f2, f32 f3, f32 f4, f32 f5);
void* fn_1_26CA0C(void* out, s32 zero, u16 idx, f32 a, f32 b);
f32 fn_1_27D7DC(void** a, void** b, f32* c, void* d);
f32 fn_1_27E8AC(f32* a, void** b, f32* c, void* d);
f32 fn_1_27F564(void** a, void* b, f32* c);
void fn_1_272F44(void* a, u32 n, void* mat, void* list, f32 f);
s32 fn_1_273344(s32 n);
void fn_1_2732D8(void* list, s32 count, void* data);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec, u8 byte,
                 void* stamp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5,
                 f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11,
                 f32 f12, f32 f13);
void fn_1_2759A4(int zero);
void fn_1_28EE64(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_2F1E90(void* a, f32* b);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_383CC(void* vec);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
extern void fn_1_2493F0(void);
u32* fn_1_97CE0(void* self, u32* elem);
}

extern "C" void fn_1_26F81C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 sx = *(f32*)(arg1 + 0x10) + *(f32*)(arg1 + 0);
    f32 sy = *(f32*)(arg1 + 0x14) + *(f32*)(arg1 + 4);
    f32 sz = *(f32*)(arg1 + 0x18) + *(f32*)(arg1 + 8);
    f32 tmp0 = sx;
    (void)tmp0;
    *(f32*)(arg0 + 0) = 0.5f * sx;
    *(f32*)(arg0 + 4) = 0.5f * sy;
    *(f32*)(arg0 + 8) = 0.5f * sz;
}

extern "C" void fn_1_26F884(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    void* pair[2];
    pair[0] = arg1_;
    void* savedArg1 = arg1_;
    f32 localC0[16];
    u8 flag100 = 0;
    s32 neg118 = -1;
    s32 neg11C = -1;
    f32 dist = fn_1_27F564(&savedArg1, arg2_, localC0);
    if (dist < *(f32*)(arg0 + 0x14)) {
        if (dist < 0.0f) {
            UserFn fn = *(UserFn*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 ||
                    *(u8*)(arg2 + 0x58) != 0) {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg4_,
                                *(char**)((char*)arg4_ + 8) +
                                    *(s32*)((char*)arg4_ + 4) * 8,
                                1, p);
                    return;
                }
                {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg3_,
                                *(char**)((char*)arg3_ + 8) +
                                    *(s32*)((char*)arg3_ + 4) * 8,
                                1, p);
                }
            }
        } else if (*(u8*)(arg1 + 0x58) == 0) {
            if (*(u8*)(arg2 + 0x58) != 0) {
                return;
            }
            fn_1_28EE64(arg1_);
            f32 lE0[12];
            fn_1_2F1E90(arg1 + 0x190, lE0);
            if (fn_1_26B18C(arg0_, arg1_, arg2_, localC0, 0.0f, 0.0f,
                            0.0f, 0.0f, 0.0f) != 0) {
                char rec[0x70];
                *(void**)(rec + 0x00) = 0;
                *(void**)(rec + 0x04) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                for (s32 i = 0; i < 16; i++) {
                    *(f32*)(rec + 0x10 + i * 4) = localC0[i];
                }
                *(u8*)(rec + 0x50) = flag100;
                *(f32*)(rec + 0x54) = lE0[0];
                *(f32*)(rec + 0x58) = lE0[1];
                *(f32*)(rec + 0x5C) = lE0[2];
                *(f32*)(rec + 0x60) = lE0[3];
                *(f32*)(rec + 0x64) = lE0[4];
                *(f32*)(rec + 0x68) = lE0[5];
                *(f32*)(rec + 0x6C) = lE0[6];
                *(f32*)(rec + 0x70) = lE0[7];
                *(f32*)(rec + 0x74) = lE0[8];
                *(f32*)(rec + 0x78) = lE0[9];
                *(f32*)(rec + 0x7C) = lE0[10];
                *(f32*)(rec + 0x80) = lE0[11];
                *(s32*)(rec + 0x88) = neg118;
                *(s32*)(rec + 0x8C) = neg11C;
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec, flag100, &lbl_1_data_3D14, *(f32*)(rec + 0x54), *(f32*)(rec + 0x58), *(f32*)(rec + 0x5c), *(f32*)(rec + 0x60), *(f32*)(rec + 0x64), *(f32*)(rec + 0x68), *(f32*)(rec + 0x6c), *(f32*)(rec + 0x70), *(f32*)(rec + 0x74), *(f32*)(rec + 0x78), *(f32*)(rec + 0x7c), *(f32*)(rec + 0x80), *(f32*)(rec + 0x84));
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    }
}

extern "C" void fn_1_26FB9C(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    fn_1_28EE64(arg1_);
    f32 in70[4];
    in70[0] = *(f32*)(arg1 + 0x174);
    in70[1] = *(f32*)(arg1 + 0x178);
    in70[2] = *(f32*)(arg1 + 0x17C);
    in70[3] = *(f32*)(arg1 + 0x180);
    void* pair20[2];
    pair20[0] = arg2_;
    void* savedArg2 = arg2_;
    u16 idx0 = *(u16*)(*(char**)(*(char**)(arg2 + 0x1E0) + 0x24));
    void* out80[8];
    fn_1_26CA0C(out80, 0, idx0, in70[1], in70[2]);
    f32 base1E0 = *(f32*)(arg1 + 0x1E0);
    f32 out130[4];
    f32 dist = fn_1_27E8AC(in70, pair20, out130, out80) - base1E0;
    u8 flag170 = 0;
    s32 neg188 = -1;
    s32 neg18C = -1;
    if (dist < *(f32*)(arg0 + 0x14)) {
        if (dist < 0.0f) {
            UserFn fn = *(UserFn*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 ||
                    *(u8*)(arg2 + 0x58) != 0) {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg4_,
                                *(char**)((char*)arg4_ + 8) +
                                    *(s32*)((char*)arg4_ + 4) * 8,
                                1, p);
                } else {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg3_,
                                *(char**)((char*)arg3_ + 8) +
                                    *(s32*)((char*)arg3_ + 4) * 8,
                                1, p);
                }
            }
            goto cleanup;
        }
        if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
            if ((void*)&flag170 != 0) {
                fn_1_2759A4(0);
            }
            goto cleanup;
        }
        {
            fn_1_28EE64(arg1_);
            f32 c60[4];
            c60[0] = in70[0] - (base1E0 * out130[0]);
            c60[1] = in70[1] - (base1E0 * out130[1]);
            c60[2] = in70[2] - (base1E0 * out130[2]);
            c60[3] = in70[3];
            f32 out50[4];
            fn_1_2F1DAC(out50, arg1 + 0x190, c60);
            f32 in160[4];
            in160[0] = out50[0];
            in160[1] = out50[1];
            in160[2] = out50[2];
            in160[3] = out50[3];
            fn_1_28EE64(arg2_);
            f32 out40[4];
            fn_1_2F1DAC(out40, arg2 + 0x150, in160);
            f32 s0 = c60[0] + out40[0];
            f32 s1 = c60[1] + out40[1];
            f32 s2 = c60[2] + out40[2];
            f32 mid0 = 0.5f * s0;
            f32 mid1 = 0.5f * s1;
            f32 mid2 = 0.5f * s2;
            if (fn_1_26B18C(arg0_, arg1_, arg2_, out130, mid1, mid0,
                            s2, s1, s0) != 0) {
                char rec[0x70];
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x08) = 0;
                *(void**)(rec + 0x0C) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                *(f32*)(rec + 0x10) = out130[0];
                *(f32*)(rec + 0x14) = out130[1];
                *(f32*)(rec + 0x18) = out130[2];
                *(f32*)(rec + 0x1C) = out130[3];
                *(f32*)(rec + 0x20) = mid0;
                *(f32*)(rec + 0x24) = mid1;
                *(f32*)(rec + 0x28) = mid2;
                *(f32*)(rec + 0x2C) = *(f32*)(out130 + 0xC);
                *(f32*)(rec + 0x30) = out50[0];
                *(f32*)(rec + 0x34) = out50[1];
                *(f32*)(rec + 0x38) = out50[2];
                *(f32*)(rec + 0x3C) = out50[3];
                *(f32*)(rec + 0x40) = out40[0];
                *(f32*)(rec + 0x44) = out40[1];
                *(f32*)(rec + 0x48) = out40[2];
                *(f32*)(rec + 0x4C) = out40[3];
                *(u8*)(rec + 0x50) = flag170;
                *(f32*)(rec + 0x54) = dist;
                *(s32*)(rec + 0x68) = neg188;
                *(s32*)(rec + 0x6C) = neg18C;
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec, flag170, &lbl_1_data_3D14, *(f32*)(rec + 0x54), *(f32*)(rec + 0x58), *(f32*)(rec + 0x5c), *(f32*)(rec + 0x60), *(f32*)(rec + 0x64), *(f32*)(rec + 0x68), *(f32*)(rec + 0x6c), *(f32*)(rec + 0x70), *(f32*)(rec + 0x74), *(f32*)(rec + 0x78), *(f32*)(rec + 0x7c), *(f32*)(rec + 0x80), *(f32*)(rec + 0x84));
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    }
cleanup:
    if ((void*)&flag170 != 0) {
        fn_1_2759A4(0);
    }
    (void)savedArg2;
    (void)pair20;
}

extern "C" void fn_1_270020(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    void* obj1 = *(void**)(arg1 + 0);
    void* obj2 = *(void**)(arg2 + 0);
    if (((Slot15Fn*)(*(char**)obj1))[15](arg1_) == 0 &&
        ((Slot15Fn*)(*(char**)obj2))[15](arg2_) == 0) {
        fn_1_28EE64(arg1_);
        f32 a174 = *(f32*)(arg1 + 0x174);
        f32 a178 = *(f32*)(arg1 + 0x178);
        f32 a17C = *(f32*)(arg1 + 0x17C);
        fn_1_28EE64(arg2_);
        f32 b178 = *(f32*)(arg2 + 0x178);
        f32 b174 = *(f32*)(arg2 + 0x174);
        f32 b17C = *(f32*)(arg2 + 0x17C);
        f32 d0 = a174 - b174;
        f32 d1 = a178 - b178;
        f32 d2 = a17C - b17C;
        f32 len2 = (d2 * d2) + ((d0 * d0) + (d1 * d1));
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
            d0 *= inv;
            d1 *= inv;
            d2 *= inv;
        } else {
            len = 0.0f;
        }
        f32 gap = len - (*(f32*)(arg1 + 0x1E0) + *(f32*)(arg2 + 0x1E0));
        if (gap < 0.0f) {
            UserFn fn = *(UserFn*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 ||
                    *(u8*)(arg2 + 0x58) != 0) {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg4_,
                                *(char**)((char*)arg4_ + 8) +
                                    *(s32*)((char*)arg4_ + 4) * 8,
                                1, p);
                    return;
                }
                {
                    void* p[2];
                    p[0] = arg1_;
                    p[1] = arg2_;
                    fn_1_2632EC(arg3_,
                                *(char**)((char*)arg3_ + 8) +
                                    *(s32*)((char*)arg3_ + 4) * 8,
                                1, p);
                }
            }
        } else if (gap < *(f32*)(arg0 + 0x14) &&
                   *(u8*)(arg1 + 0x58) == 0) {
            if (*(u8*)(arg2 + 0x58) != 0) {
                return;
            }
            f32 half = (gap * 0.5f) + *(f32*)(arg2 + 0x1E0);
            f32 m0 = half * d0;
            f32 m1 = half * d1;
            f32 m2 = half * d2;
            f32 s0 = b174 + m0;
            f32 s1 = b178 + m1;
            f32 s2 = b17C + m2;
            char rec[0x70];
            *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            *(void**)(rec + 0x08) = 0;
            *(void**)(rec + 0x0C) = 0;
            *(void**)(rec + 0x00) = lbl_1_data_3D14;
            *(void**)(rec + 0x08) = arg1_;
            *(void**)(rec + 0x0C) = arg2_;
            *(f32*)(rec + 0x10) = d0;
            *(f32*)(rec + 0x14) = d1;
            *(f32*)(rec + 0x18) = d2;
            *(f32*)(rec + 0x1C) = gap;
            *(f32*)(rec + 0x20) = s0;
            *(f32*)(rec + 0x24) = s1;
            *(f32*)(rec + 0x28) = s2;
            if (fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)rec,
                            0.0f, 0.0f, s1, s2, m0) != 0) {
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec, 0, &lbl_1_data_3D14, *(f32*)(rec + 0x54), *(f32*)(rec + 0x58), *(f32*)(rec + 0x5c), *(f32*)(rec + 0x60), *(f32*)(rec + 0x64), *(f32*)(rec + 0x68), *(f32*)(rec + 0x6c), *(f32*)(rec + 0x70), *(f32*)(rec + 0x74), *(f32*)(rec + 0x78), *(f32*)(rec + 0x7c), *(f32*)(rec + 0x80), *(f32*)(rec + 0x84));
            }
            *(void**)(rec + 0x00) = lbl_1_data_3D14;
            *(void**)(rec + 0x00) = lbl_1_data_3CF0;
        }
    } else {
        char arr1B0[0x40];
        fn_80007024(arr1B0, (void*)&fn_1_2493F0, 0, 0x10, 4);
        void* saved1 = arg1_;
        char arr160[0x40];
        fn_80007024(arr160, (void*)&fn_1_2493F0, 0, 0x10, 4);
        void* saved2 = arg2_;
        s32 local130 = 0;
        s32 neg148 = -1;
        s32 neg14C = -1;
        f32 local190local[4];
        f32 outF0[4];
        fn_1_26CA0C(&local130, 0, 0, 0.0f, 0.0f);
        f32 dist = fn_1_27D7DC(&saved1, &saved2, outF0,
                               (void*)&local130);
        if (dist < *(f32*)(arg0 + 0x14)) {
            if (dist < 0.0f) {
                UserFn fn = *(UserFn*)(arg0 + 0xAC);
                if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                    if (*(u8*)(arg1 + 0x58) != 0 ||
                        *(u8*)(arg2 + 0x58) != 0) {
                        void* p[2];
                        p[0] = arg1_;
                        p[1] = arg2_;
                        fn_1_2632EC(arg4_,
                                    *(char**)((char*)arg4_ + 8) +
                                        *(s32*)((char*)arg4_ + 4) * 8,
                                    1, p);
                    } else {
                        void* p[2];
                        p[0] = arg1_;
                        p[1] = arg2_;
                        fn_1_2632EC(arg3_,
                                    *(char**)((char*)arg3_ + 8) +
                                        *(s32*)((char*)arg3_ + 4) * 8,
                                    1, p);
                    }
                }
                goto cleanup2;
            }
            if (*(u8*)(arg1 + 0x58) != 0 ||
                *(u8*)(arg2 + 0x58) != 0) {
                fn_1_2759A4(0);
                goto cleanup2;
            }
            {
                char rec[0x70];
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x08) = 0;
                *(void**)(rec + 0x0C) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                *(f32*)(rec + 0x10) = outF0[0];
                *(f32*)(rec + 0x14) = outF0[1];
                *(f32*)(rec + 0x18) = outF0[2];
                *(f32*)(rec + 0x1C) = outF0[3];
                *(f32*)(rec + 0x20) = dist;
                if (fn_1_26B18C(arg0_, arg1_, arg2_, outF0, 0.0f,
                                *(f32*)(rec + 0x20), outF0[2], outF0[1],
                                outF0[0]) != 0) {
                    fn_1_274AA0(arg5_,
                                *(char**)((char*)arg5_ + 8) +
                                    *(s32*)((char*)arg5_ + 4) * 0x80,
                                1, rec, 0, &lbl_1_data_3D14, *(f32*)(rec + 0x54), *(f32*)(rec + 0x58), *(f32*)(rec + 0x5c), *(f32*)(rec + 0x60), *(f32*)(rec + 0x64), *(f32*)(rec + 0x68), *(f32*)(rec + 0x6c), *(f32*)(rec + 0x70), *(f32*)(rec + 0x74), *(f32*)(rec + 0x78), *(f32*)(rec + 0x7c), *(f32*)(rec + 0x80), *(f32*)(rec + 0x84));
                }
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    cleanup2:
        fn_1_2759A4(0);
    }
}

extern "C" void fn_1_270648(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    void* saved = arg1_;
    u32* p = *(u32**)(arg0 + 0x70);
    u32* pend = p + *(s32*)(arg0 + 0x6C);
    while (p != pend && *p != (u32)arg1_) {
        p++;
    }
    if (p == pend) {
        fn_1_23A1C8(arg0 + 0x68, pend, 1, &saved);
    }
    fn_1_383CC(arg0 + 0x98);
    void* matchA = 0;
    void* matchB = 0;
    char* rec = *(char**)(arg0 + 0x100);
    char* recEnd = rec + *(s32*)(arg0 + 0xFC) * 0x80;
    while (rec != recEnd) {
        void* ra = *(void**)(rec + 8);
        void* rb = *(void**)(rec + 0xC);
        u8 drop = 0;
        if ((ra == matchA && rb == matchB) ||
            (rb == matchA && ra == matchB)) {
            drop = 1;
        }
        if (drop == 0) {
            void* foundA = 0;
            void* foundB = 0;
            char* e1 = *(char**)(arg0 + 0xA0);
            char* e1end = e1 + *(s32*)(arg0 + 0x9C) * 8;
            char* e = e1;
            while (e != e1end) {
                void* ea = *(void**)(e + 0);
                void* eb = *(void**)(e + 4);
                if ((ea == ra && eb == rb) || (eb == ra && ea == rb)) {
                    foundA = ea;
                    foundB = eb;
                    break;
                }
                e += 8;
            }
            (void)foundA;
            (void)foundB;
            if (e == e1end) {
                char* bA = *(char**)((char*)ra + 0x18);
                char* bB = *(char**)((char*)rb + 0x18);
                if ((bA == (char*)saved &&
                     (*(u8*)(bB + 0x18) & 0x20) == 0) ||
                    (bB == (char*)saved &&
                     (*(u8*)(bA + 0x18) & 0x20) == 0)) {
                    fn_1_2632EC(arg0 + 0x5C,
                                *(char**)(arg0 + 0x64) +
                                    *(s32*)(arg0 + 0x60) * 8,
                                1, (void**)(rec + 8));
                    fn_1_2632EC(arg0 + 0x98,
                                *(char**)(arg0 + 0xA0) +
                                    *(s32*)(arg0 + 0x9C) * 8,
                                1, (void**)(rec + 8));
                    matchA = ra;
                    matchB = rb;
                }
            }
        }
        rec += 0x80;
    }
}

extern "C" void fn_1_27089C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* rec = *(char**)(arg1 + 8);
    char* recEnd = rec + *(s32*)(arg1 + 4) * 0x80;
    while (rec != recEnd) {
        char* bodyC = *(char**)(rec + 0xC);
        char* bodyA18 = *(char**)(*(char**)(rec + 8) + 0x18);
        u8 byteA = *(u8*)(bodyA18 + 0x18);
        if ((byteA & 0x20) == 0 && (byteA & 0x70) == 0) {
            fn_1_270A54(arg0_, *(void**)(rec + 0xC));
        } else {
            char* bodyB18 = *(char**)(bodyC + 0x18);
            u8 byteB = *(u8*)(bodyB18 + 0x18);
            (void)bodyB18;
            if ((byteB & 0x20) == 0 && (byteB & 0x70) == 0) {
                fn_1_270A54(arg0_, bodyC);
            }
        }
        rec += 0x80;
    }
    u8 flag5 = 0;
    void** p1 = *(void***)(arg0 + 0x70);
    void** p1end = p1 + *(s32*)(arg0 + 0x6C);
    while (p1 != p1end) {
        void* obj = *p1;
        if ((*(u8*)(*(char**)((char*)obj + 0x18) + 0x18) & 0x20) == 0) {
            flag5 = 1;
            break;
        }
        p1++;
    }
    u8 flag4 = 0;
    void** p2 = *(void***)(arg0 + 0x7C);
    void** p2end = p2 + *(s32*)(arg0 + 0x78);
    while (p2 != p2end) {
        void* obj = *p2;
        if ((*(u8*)(*(char**)((char*)obj + 0x18) + 0x18) & 0x20) != 0) {
            flag4 = 1;
            break;
        }
        p2++;
    }
    *(s32*)(arg0 + 0x6C) = 0;
    *(s32*)(arg0 + 0x78) = 0;
    fn_1_262EAC(arg0_, flag4, flag5);
}

extern "C" void fn_1_270A18(void* arg0, void* arg1) {
    fn_1_270A54(arg0, arg1);
    fn_1_262EAC(arg0, 1, 0);
}

extern "C" void fn_1_270A54(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    void* saved = arg1_;
    ((Slot7Fn*)(*(char**)arg1_))[7](arg1_, 1, 0);
    u32* p = *(u32**)(arg0 + 0x7C);
    u32* pend = p + *(s32*)(arg0 + 0x78);
    while (p != pend && *p != (u32)arg1_) {
        p++;
    }
    if (p == pend) {
        fn_1_23A1C8(arg0 + 0x74, pend, 1, &saved);
    }
    struct Vec3 list3C;
    list3C.f0 = 0;
    list3C.count = 0;
    list3C.data = 0;
    char* item = *(char**)(arg0 + 0x64);
    char* itemEnd = item + *(s32*)(arg0 + 0x60) * 8;
    while (item != itemEnd) {
        void* ia = *(void**)(item + 0);
        void* ib = *(void**)(item + 4);
        char* bodyA = *(char**)((char*)ia + 0x18);
        char* bodyB = *(char**)((char*)ib + 0x18);
        if (bodyA == (char*)saved || bodyB == (char*)saved) {
            void* list2Cdata = 0;
            s32 list2Ccount = 0;
            void* list34data = 0;
            s32 list34count = 0;
            struct Vec3 listA;
            struct Vec3 listB;
            listA.f0 = 0;
            listA.count = 0;
            listA.data = 0;
            listB.f0 = 0;
            listB.count = 0;
            listB.data = 0;
            ((Slot10Fn*)(*(char**)bodyA))[10](bodyA, &listA);
            ((Slot10Fn*)(*(char**)bodyB))[10](bodyB, &listB);
            u32* ia2 = (u32*)listA.data;
            u32* ia2end = ia2 + listA.count;
            u32* ib2 = (u32*)listB.data;
            u32* ib2end = ib2 + listB.count;
            for (u32* qa = ia2; qa != ia2end; qa++) {
                for (u32* qb = ib2; qb != ib2end; qb++) {
                    void* va = *(void**)*qa;
                    void* vb = *(void**)*qb;
                    s32 ka = *(s32*)((char*)va + 0x14);
                    s32 kb = *(s32*)((char*)vb + 0x14);
                    void* pair[2];
                    if (kb < ka ||
                        (kb == ka && *(u32*)((char*)vb + 0x50) <
                                        *(u32*)((char*)va + 0x50))) {
                        pair[0] = va;
                        pair[1] = vb;
                    } else {
                        pair[0] = vb;
                        pair[1] = va;
                    }
                    fn_1_2632EC(arg0 + 0x44,
                                *(char**)(arg0 + 0x4C) +
                                    *(s32*)(arg0 + 0x48) * 8,
                                1, pair);
                }
            }
            char* other =
                (bodyA == (char*)saved) ? bodyB : bodyA;
            u8 byteO = *(u8*)(*(char**)(other + 0x18) + 0x18);
            (void)byteO;
            if ((byteO & 0x70) == 0) {
                fn_1_23A1C8(&list3C,
                            (void*)(list3C.data + list3C.count * 4),
                            1, &other);
            }
            *(void**)(item + 0) =
                *(void**)(itemEnd - 8 + 0);
            *(void**)(item + 4) =
                *(void**)(itemEnd - 8 + 4);
            fn_1_2732D8(arg0 + 0x5C, *(s32*)(arg0 + 0x60) - 1,
                        *(char**)(arg0 + 0x64));
            if (listA.data != 0) {
                fn_1_236D24((void*)listA.data);
            }
            if (listB.data != 0) {
                fn_1_236D24((void*)listB.data);
            }
            item = *(char**)(arg0 + 0x64);
            itemEnd = item + *(s32*)(arg0 + 0x60) * 8;
            continue;
        }
        item += 8;
    }
    u32* q = (u32*)list3C.data;
    u32* qend = q + list3C.count;
    while (q != qend) {
        fn_1_270A54(arg0_, *(void**)*q);
        q++;
    }
    if (list3C.data != 0) {
        fn_1_236D24((void*)list3C.data);
    }
}
