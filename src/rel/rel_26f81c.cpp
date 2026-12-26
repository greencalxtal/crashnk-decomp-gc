// Cut from the unit at 0x26F81C: only .text 0x26F81C..0x270648; the rest of that
// range is owned by other units.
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
void fn_1_274AA0(void* list, void* end, s32 one, void* rec);
void fn_1_2759A4(void* vec, int zero);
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

// Closest-point result, copied whole into the 0x80-byte record at +0x10.
struct Contact {
    f32 normal[4];   // 0x00
    f32 mid[4];      // 0x10
    f32 localA[4];   // 0x20
    f32 localB[4];   // 0x30
    u8 valid;        // 0x40
    f32 dist;        // 0x44
    f32 pad48[4];    // 0x48
    s32 f58;
    s32 f5C;
};

extern "C" void fn_1_26F884(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    void* pair[2];
    pair[0] = arg1_;
    void* shape[8];  // fn_1_27F564 caches points after the body pointer
    shape[0] = arg1_;
    Contact c;
    c.valid = 0;
    c.f58 = -1;
    c.f5C = -1;
    f32 dist = fn_1_27F564(shape, arg2_, c.normal);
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
            fn_1_2F1E90(arg1 + 0x190, c.localA);
            if (fn_1_26B18C(arg0_, arg1_, arg2_, c.normal, 0.0f, 0.0f,
                            0.0f, 0.0f, 0.0f) != 0) {
                char rec[0x90];
                *(void**)(rec + 0x00) = 0;
                *(void**)(rec + 0x04) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                *(Contact*)(rec + 0x10) = c;
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec);
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    }
}

// Simplex cache filled by fn_1_26CA0C; the vector at 0x24 is freed by fn_1_2759A4.
struct SimplexCache {
    void* points[8];
    s32 n;           // 0x20
    s32 vec[3];      // 0x24
};

struct TriArg {
    void* obj;
    u16 idx;         // 0x04
};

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
    u16 idx0 = *(u16*)(*(char**)(*(char**)(arg2 + 0x1E0) + 0x24));
    TriArg pair20;
    pair20.obj = arg2_;
    pair20.idx = idx0;
    SimplexCache out80;
    fn_1_26CA0C(&out80, 0, idx0, in70[1], in70[2]);
    f32 base1E0 = *(f32*)(arg1 + 0x1E0);
    Contact c;
    c.valid = 0;
    c.f58 = -1;
    c.f5C = -1;
    f32 dist = fn_1_27E8AC(in70, (void**)&pair20, c.normal, (void**)&out80) - base1E0;
    c.dist = dist;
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
            goto cleanup;
        }
        {
            fn_1_28EE64(arg1_);
            f32 c60[4];
            c60[0] = in70[0] - (base1E0 * c.normal[0]);
            c60[1] = in70[1] - (base1E0 * c.normal[1]);
            c60[2] = in70[2] - (base1E0 * c.normal[2]);
            c60[3] = in70[3];
            fn_1_2F1DAC(c.localA, arg1 + 0x190, c60);
            fn_1_28EE64(arg2_);
            f32 out40[4];
            fn_1_2F1DAC(out40, arg2 + 0x150, c.localB);
            f32 s0 = c60[0] + out40[0];
            f32 s1 = c60[1] + out40[1];
            f32 s2 = c60[2] + out40[2];
            c.mid[0] = 0.5f * s0;
            c.mid[1] = 0.5f * s1;
            c.mid[2] = 0.5f * s2;
            c.mid[3] = in70[3];
            if (fn_1_26B18C(arg0_, arg1_, arg2_, c.normal, 0.0f, 0.0f,
                            s2, s1, s0) != 0) {
                char rec[0x90];
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x08) = 0;
                *(void**)(rec + 0x0C) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                *(Contact*)(rec + 0x10) = c;
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec);
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    }
cleanup:
    fn_1_2759A4(out80.vec, 0);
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
            char rec[0x90];
            *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            *(void**)(rec + 0x08) = 0;
            *(void**)(rec + 0x0C) = 0;
            *(void**)(rec + 0x00) = lbl_1_data_3D14;
            *(void**)(rec + 0x08) = arg1_;
            *(void**)(rec + 0x0C) = arg2_;
            *(f32*)(rec + 0x10) = d0;
            *(f32*)(rec + 0x14) = d1;
            *(f32*)(rec + 0x18) = d2;
            *(u8*)(rec + 0x50) = 0;
            *(s32*)(rec + 0x68) = -1;
            *(s32*)(rec + 0x6C) = -1;
            *(f32*)(rec + 0x54) = gap;
            *(f32*)(rec + 0x20) = s0;
            *(f32*)(rec + 0x24) = s1;
            *(f32*)(rec + 0x28) = s2;
            if (fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)(rec + 0x10),
                            0.0f, 0.0f, s1, s2, m0) != 0) {
                fn_1_274AA0(arg5_,
                            *(char**)((char*)arg5_ + 8) +
                                *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, rec);
            }
            *(void**)(rec + 0x00) = lbl_1_data_3D14;
            *(void**)(rec + 0x00) = lbl_1_data_3CF0;
        }
    } else {
        // {object, 0xC pad, four support points}
        char support1[0x50];
        char support2[0x50];
        fn_80007024(support1 + 0x10, (void*)&fn_1_2493F0, 0, 0x10, 4);
        *(void**)support1 = arg1_;
        fn_80007024(support2 + 0x10, (void*)&fn_1_2493F0, 0, 0x10, 4);
        *(void**)support2 = arg2_;
        Contact c;
        c.valid = 0;
        c.f58 = -1;
        c.f5C = -1;
        SimplexCache cache;
        fn_1_26CA0C(&cache, 0, 0, 0.0f, 0.0f);
        f32 dist = fn_1_27D7DC((void**)support1, (void**)support2, c.normal,
                               &cache);
        c.dist = dist;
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
                goto cleanup2;
            }
            {
                char rec[0x90];
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
                *(void**)(rec + 0x08) = 0;
                *(void**)(rec + 0x0C) = 0;
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x08) = arg1_;
                *(void**)(rec + 0x0C) = arg2_;
                *(Contact*)(rec + 0x10) = c;
                if (fn_1_26B18C(arg0_, arg1_, arg2_, c.normal, 0.0f, dist,
                                0.0f, 0.0f, 0.0f) != 0) {
                    fn_1_274AA0(arg5_,
                                *(char**)((char*)arg5_ + 8) +
                                    *(s32*)((char*)arg5_ + 4) * 0x80,
                                1, rec);
                }
                *(void**)(rec + 0x00) = lbl_1_data_3D14;
                *(void**)(rec + 0x00) = lbl_1_data_3CF0;
            }
        }
    cleanup2:
        fn_1_2759A4(cache.vec, 0);
    }
}

extern "C" void fn_1_270648(void* arg0_, void* arg1_);

extern "C" void fn_1_27089C(void* arg0_, void* arg1_);

extern "C" void fn_1_270A18(void* arg0, void* arg1);

extern "C" void fn_1_270A54(void* arg0_, void* arg1_);
