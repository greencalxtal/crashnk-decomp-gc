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

extern "C" void fn_1_26E990(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    for (s32 i = 0; i < 12; i++) {
        *(f32*)(arg0 + i * 4) = *(f32*)(arg1 + i * 4);
    }
}

extern "C" void fn_1_26E9F4(void* arg0, void** arg1, void* arg2,
                            void* arg3, void* arg4, void* arg5) {
    void* obj = *arg1;
    if (((Slot15Fn*)(*(char**)obj))[15](arg1) != 0) {
        return;
    }
    fn_1_26EA6C(arg0, arg1, arg2, arg3, arg4, arg5);
}

extern "C" void fn_1_26F550(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    UserFn fn = *(UserFn*)(arg0 + 0xAC);
    if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
        if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
            void* pair[2];
            pair[0] = arg1_;
            pair[1] = arg2_;
            fn_1_2632EC(arg4_, *(char**)((char*)arg4_ + 8) +
                                    *(s32*)((char*)arg4_ + 4) * 8,
                        1, pair);
            return;
        }
        {
            void* pair[2];
            pair[0] = arg1_;
            pair[1] = arg2_;
            fn_1_2632EC(arg3_, *(char**)((char*)arg3_ + 8) +
                                    *(s32*)((char*)arg3_ + 4) * 8,
                        1, pair);
        }
    }
}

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
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* bodyA = *(char**)(arg2 + 0x18);
    if ((*(u8*)(bodyA + 0x18) & 0x40) != 0 &&
        *(u32*)(arg2 + 0x1E4) != 0) {
        fn_1_28EE64(arg2_);
        f32 local140[4];
        fn_1_26F81C(local140, arg1 + 0x20);
        f32 local150[4];
        fn_1_2F1DAC(local150, arg2 + 0x190, local140);
        f32 in130[4];
        in130[0] = local150[0];
        in130[1] = local150[1];
        in130[2] = local150[2];
        f32 tf5 = *(f32*)(arg0 + 0x14) + *(f32*)(arg1 + 0x1E0);
        f32 tf42 = tf5 + *(f32*)(arg0 + 0x14);
        in130[3] = tf42;
        struct IdxList {
            void** indices;
            s32 count;
            u32 capFlag;
        };
        struct IdxList idx;
        s32 idxTail = 0;
        idx.indices = (void**)&idxTail;
        idx.count = 0;
        idx.capFlag = 0x80000080;
        f32 local1C0[12];
        fn_1_2B06A8(local1C0, *(u32*)(arg2 + 0x1E4), in130,
                    (void**)&idx.indices, (void*)&idxTail,
                    local150[2], local150[1], local150[0], tf42, tf5);
        char* triBase = *(char**)(arg2 + 0x1E0);
        u32* triangles = *(u32**)(triBase + 0x24);
        char* points = *(char**)(triBase + 0x18);
        if (idx.count == 0) {
            if ((idx.capFlag & 0x80000000) == 0) {
                fn_1_236F64(idx.indices, idx.capFlag * 8, 4);
            }
        } else {
            void* pair3C[2];
            void* pair40[2];
            pair3C[0] = arg1_;
            pair3C[1] = arg2_;
            pair40[0] = arg1_;
            pair40[1] = arg2_;
            fn_1_28EE64(arg2_);
            char* mat = arg2 + 0x150;
            s32 i = 0;
            s32 off = 0;
            while (i < idx.count) {
                char* item = (char*)triangles +
                             *(u32*)((char*)idx.indices + off) * 6;
                f32 triVec[12];
                fn_80007024(triVec, (void*)&fn_1_2493F0, 0, 0x10, 3);
                char* triOut[12];
                fn_1_26F6FC(triOut, points, item);
                s32 idxB = *(u16*)(item + 2);
                char* p0 = points + ((*(u16*)(item + 0) * 0x10) & 0xFFFF0);
                char* p1 = points + ((*(u16*)(item + 2) * 0x10) & 0xFFFF0);
                char* p2 = points + ((*(u16*)(item + 4) * 0x10) & 0xFFFF0);
                f32 out100[4];
                f32 out110[4];
                f32 out120[4];
                fn_1_2F1DAC(out100, (f32*)mat, p2);
                fn_1_2F1DAC(out110, (f32*)mat, p1);
                fn_1_2F1DAC(out120, (f32*)mat, p0);
                fn_1_26F698(triVec, out120, out110, out100);
                f32 rec[4];
                rec[0] = 0.0f;
                rec[1] = 0.0f;
                rec[2] = -1.0f;
                rec[3] = -1.0f;
                f32 localF0[4];
                fn_1_26F630(localF0, arg1_);
                u32 distSlot;
                f32 dist = fn_1_280FF4(triVec, localF0, (f32*)rec,
                                       &distSlot,
                                       *(f32*)(arg1 + 0x1E0),
                                       *(f32*)(arg0 + 0x14), localF0[0]);
                s32 recIdx = (s32)(((char*)item -
                                   *(char**)(triBase + 0x24)) / 6);
                if (dist < 0.0f) {
                    fn_1_26F550(arg0_, arg1_, arg2_, arg3_, arg4_);
                    if ((idx.capFlag & 0x80000000) == 0) {
                        fn_1_236F64(idx.indices, idx.capFlag * 8, 4);
                    }
                    return;
                }
                if (*(u8*)(arg1 + 0x58) == 0 &&
                    *(u8*)(arg2 + 0x58) == 0 &&
                    dist < *(f32*)(arg0 + 0x14) &&
                    fn_1_26B18C(arg0_, arg1_, arg2_, rec) != 0) {
                    f32 rec2[12];
                    fn_1_26E7A4(rec2, pair3C, rec);
                    u32 distU = distSlot;
                    char out590[32];
                    if (fn_1_281954(out590, item, points, &distU,
                                    (void*)triangles,
                                    (void**)&idx.indices, mat) != 0) {
                        fn_1_274AA0(arg5_,
                                    *(char**)((char*)arg5_ + 8) +
                                        *(s32*)((char*)arg5_ + 4) * 0x80,
                                    1, rec2);
                    }
                    *(void**)(rec2 + 0) = lbl_1_data_3D14;
                    *(void**)(rec2 + 0) = lbl_1_data_3CF0;
                } else if (*(u8*)(arg1 + 0x58) != 0 ||
                           *(u8*)(arg2 + 0x58) != 0) {
                    if ((idx.capFlag & 0x80000000) == 0) {
                        fn_1_236F64(idx.indices, idx.capFlag * 8, 4);
                    }
                } else if ((idx.capFlag & 0x80000000) == 0) {
                    fn_1_236F64(idx.indices, idx.capFlag * 8, 4);
                }
                off += 8;
                i += 1;
            }
        }
        return;
    }
    if ((*(u8*)(bodyA + 0x18) & 0x40) != 0) {
        char* listSrc = *(char**)(arg2 + 0x1E8);
        if (listSrc != 0) {
            fn_1_28EE64(arg2_);
            f32 localD0[4];
            fn_1_26F81C(localD0, arg1 + 0x20);
            f32 localE0[4];
            fn_1_2F1DAC(localE0, arg2 + 0x190, localD0);
            f32 in1A0[4];
            in1A0[0] = localE0[0];
            in1A0[1] = localE0[1];
            in1A0[2] = localE0[2];
            in1A0[3] = localE0[3];
            f32 out320[12];
            fn_1_282588(out320, in1A0, *(void**)(arg1 + 0x1E0),
                        *(f32*)(arg0 + 0x14), localE0);
            struct Vec3 list190;
            list190.f0 = 0;
            list190.count = 0;
            list190.data = 0;
            fn_1_284264(listSrc, out320, &list190, *(void**)listSrc);
            if (list190.count == 0) {
                fn_1_267268(&list190, -1);
                return;
            }
            void* pair34[2];
            void* pair38[2];
            pair34[0] = arg1_;
            pair34[1] = arg2_;
            pair38[0] = arg1_;
            pair38[1] = arg2_;
            fn_1_28EE64(arg2_);
            char* mat = arg2 + 0x150;
            u32* items = (u32*)list190.data;
            u32* itemsEnd =
                (u32*)(list190.data + list190.count * 4);
            while (items != itemsEnd) {
                void* item = *(void**)items;
                f32 triVec[12];
                fn_80007024(triVec, (void*)&fn_1_2493F0, 0, 0x10, 3);
                char* triOut[12];
                fn_1_26F6FC(triOut, *(void**)(*(char**)(arg2 + 0x1E0) + 0x18),
                            item);
                s32 idxB = *(u16*)((char*)item + 2);
                char* pointsB = (char*)*(void**)(*(char**)(arg2 + 0x1E0) + 0x18);
                char* p0 = pointsB +
                           ((*(u16*)item * 0x10) & 0xFFFF0);
                char* p1 = pointsB + ((idxB * 0x10) & 0xFFFF0);
                char* p2 = pointsB +
                           ((*(u16*)((char*)item + 4) * 0x10) & 0xFFFF0);
                f32 outA0[4];
                f32 outB0[4];
                f32 outC0[4];
                fn_1_2F1DAC(outA0, (f32*)mat, p2);
                fn_1_2F1DAC(outB0, (f32*)mat, p1);
                fn_1_2F1DAC(outC0, (f32*)mat, p0);
                fn_1_26F698(triVec, outC0, outB0, outA0);
                f32 rec2[4];
                rec2[0] = 0.0f;
                rec2[1] = 0.0f;
                rec2[2] = -1.0f;
                rec2[3] = -1.0f;
                f32 local90[4];
                fn_1_26F630(local90, arg1_);
                f32 in180[4];
                in180[0] = local90[0];
                in180[1] = local90[1];
                in180[2] = local90[2];
                in180[3] = local90[3];
                u32 distU = 0;
                f32 dist = fn_1_280FF4(triVec, in180, (f32*)rec2,
                                       &distU, *(f32*)(arg1 + 0x1E0),
                                       *(f32*)(arg0 + 0x14),
                                       local90[0]);
                (void)idxB;
                (void)p2;
                if (dist < 0.0f) {
                    fn_1_26F550(arg0_, arg1_, arg2_, arg3_, arg4_);
                    fn_1_267268(&list190, -1);
                    return;
                }
                if (*(u8*)(arg1 + 0x58) == 0 &&
                    *(u8*)(arg2 + 0x58) == 0 &&
                    dist < *(f32*)(arg0 + 0x14) &&
                    fn_1_26B18C(arg0_, arg1_, arg2_, rec2) != 0) {
                    f32 rec4A0[12];
                    fn_1_26E7A4(rec4A0, pair34, rec2);
                    char out4B0[32];
                    if (fn_1_281338(out4B0, item, pointsB, &distU,
                                    &list190, mat) != 0) {
                        fn_1_274AA0(arg5_,
                                    *(char**)((char*)arg5_ + 8) +
                                        *(s32*)((char*)arg5_ + 4) * 0x80,
                                    1, rec4A0);
                    }
                    *(void**)(rec4A0 + 0) = lbl_1_data_3D14;
                    *(void**)(rec4A0 + 0) = lbl_1_data_3CF0;
                }
                items++;
            }
            fn_1_267268(&list190, -1);
            return;
        }
    }
    {
        struct Vec3 list170;
        list170.f0 = 0;
        list170.count = 0;
        list170.data = 0;
        if (*(u32*)(arg2 + 0x1EC) != 0) {
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            u32 n = *(u32*)(arg2 + 0x1EC);
            f32 m1E0[16];
            fn_1_2F1884(m1E0, arg1 + 0x150);
            f32 m220[12];
            fn_1_2F1F24(m220, m1E0, arg2 + 0x150);
            fn_1_272F44(arg1 + 0x20, n, m220, &list170,
                        *(f32*)(arg0 + 0x14));
        } else {
            char* triBase = *(char**)(arg2 + 0x1E0);
            s32 off = 0;
            u32 i = 0;
            while (i < (u32)*(s32*)(triBase + 0x20)) {
                void* itemPtr = (void*)((char*)*(void**)(triBase + 0x24) + off);
                fn_1_23A1C8(&list170,
                            (void*)(list170.data + list170.count * 4),
                            1, &itemPtr);
                off += 6;
                i += 1;
            }
            if (list170.count > 1) {
                u32* arr = (u32*)list170.data;
                u32* arrEnd = arr + list170.count;
                s32 remain = (s32)list170.count;
                while (arr < arrEnd - 1) {
                    u32 shuffleIdx = fn_1_273344(remain) * 4;
                    u32 tmp = *arr;
                    *arr = *(u32*)((char*)arr + shuffleIdx);
                    *(u32*)((char*)arr + shuffleIdx) = tmp;
                    remain -= 1;
                    arr++;
                }
            }
        }
        if (list170.count == 0) {
            fn_1_267268(&list170, -1);
            return;
        }
        void* pair2C[2];
        void* pair30[2];
        pair2C[0] = arg1_;
        pair2C[1] = arg2_;
        pair30[0] = arg1_;
        pair30[1] = arg2_;
        fn_1_28EE64(arg2_);
        char* mat = arg2 + 0x150;
        u32* items = (u32*)list170.data;
        u32* itemsEnd = (u32*)(list170.data + list170.count * 4);
        while (items != itemsEnd) {
            void* item = *(void**)items;
            f32 triVec[12];
            fn_80007024(triVec, (void*)&fn_1_2493F0, 0, 0x10, 3);
            char* triOut[12];
            fn_1_26F6FC(triOut, *(void**)(*(char**)(arg2 + 0x1E0) + 0x18),
                        item);
            s32 idxB = *(u16*)((char*)item + 2);
            char* pointsB = (char*)*(void**)(
                *(char**)(arg2 + 0x1E0) + 0x18);
            char* p0 = pointsB + ((*(u16*)item * 0x10) & 0xFFFF0);
            char* p1 = pointsB + ((idxB * 0x10) & 0xFFFF0);
            char* p2 = pointsB +
                       ((*(u16*)((char*)item + 4) * 0x10) & 0xFFFF0);
            f32 out60[4];
            f32 out70[4];
            f32 out80[4];
            fn_1_2F1DAC(out60, (f32*)mat, p2);
            fn_1_2F1DAC(out70, (f32*)mat, p1);
            fn_1_2F1DAC(out80, (f32*)mat, p0);
            (void)p2;
            fn_1_26F698(triVec, out80, out70, out60);
            f32 rec[4];
            rec[0] = 0.0f;
            rec[1] = 0.0f;
            rec[2] = -1.0f;
            rec[3] = -1.0f;
            f32 local50[4];
            fn_1_26F630(local50, arg1_);
            f32 in160[4];
            in160[0] = local50[0];
            in160[1] = local50[1];
            in160[2] = local50[2];
            in160[3] = local50[3];
            u32 distU = 0;
            f32 dist = fn_1_280FF4(triVec, in160, (f32*)rec, &distU,
                                   *(f32*)(arg1 + 0x1E0),
                                   *(f32*)(arg0 + 0x14), local50[0]);
            if (dist < 0.0f) {
                fn_1_26F550(arg0_, arg1_, arg2_, arg3_, arg4_);
                fn_1_267268(&list170, -1);
                return;
            }
            if (*(u8*)(arg1 + 0x58) == 0 &&
                *(u8*)(arg2 + 0x58) == 0 &&
                dist < *(f32*)(arg0 + 0x14) &&
                fn_1_26B18C(arg0_, arg1_, arg2_, rec) != 0) {
                f32 rec3C0[12];
                fn_1_26E7A4(rec3C0, pair2C, rec);
                u32 distU2 = distU;
                char out3D0[32];
                if (fn_1_281338(out3D0, item, pointsB, &distU2,
                                &list170, mat) != 0) {
                    fn_1_274AA0(arg5_,
                                *(char**)((char*)arg5_ + 8) +
                                    *(s32*)((char*)arg5_ + 4) * 0x80,
                                1, rec3C0);
                }
                *(void**)(rec3C0 + 0) = lbl_1_data_3D14;
                *(void**)(rec3C0 + 0) = lbl_1_data_3CF0;
            }
            items++;
        }
        fn_1_267268(&list170, -1);
    }
}
