// REL unit .text 0x26CAFC..0x26D3C0: fn_1_26CAFC
// backward merge pass over 0x60-byte elements
// (fn_1_2F1DAC transforms at +0x20/+0x30, distance
// test vs arg0+0x10; keep: midpoint*0.5 into
// +0x10/+0x14/+0x18, ambient at +0x1C, dot product
// at +0x44; else swap-remove with last element and
// count decrement); fn_1_26CD3C contact builder
// (fn_1_28EE64/fn_1_2F1F24 setup, fn_1_275874 lists,
// slot-9 test with fn_1_2632EC appends, per-point
// fn_1_26B18C test and fn_1_274AA0 record append).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_361D8[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];

typedef u32 (*Slot9Fn)(void* self, void* a, s32 b, void* c, void* d,
                        f32 e);
typedef u8 (*UserFn)(void* a, void* b, int zero);

extern "C" {
void fn_1_26CAFC(void* arg0, void* arg1, void* arg2);
void fn_1_26CD3C(void* arg0, void* arg1, void* arg2, void* arg3,
                 void* arg4, void* arg5);
void fn_1_2F1DAC(f32* out, void* transform, void* point);
void fn_1_28EE64(void* self);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_2F1E2C(void* a, void* b);
void fn_1_28AC68(f32* out, void* arg1, s32 idx);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, f32* p, f32 f1, f32 f2,
               f32 f3, f32 f4, f32 f5);
void fn_1_275874(void* list, s32 n, void* out);
void fn_1_273AA4(void* list, s32 n, void* arg);
void fn_1_1DAA48(void* list, int zero);
void fn_1_236D24(void* ptr);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec, u8 byte,
                 void* stamp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5,
                 f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11,
                 f32 f12, f32 f13);
}

extern "C" void fn_1_26CAFC(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    s32 i = *(s32*)(arg0 + 4);
    s32 off = i * 0x60;
    f32 ambient;
    while (i != 0) {
        i -= 1;
        off -= 0x60;
        char* elem = *(char**)(arg0 + 8) + off;
        f32 ta[4];
        f32 tb[4];
        fn_1_2F1DAC(ta, arg1, elem + 0x20);
        fn_1_2F1DAC(tb, arg2, elem + 0x30);
        f32 dy = ta[1] - tb[1];
        f32 dx = ta[0] - tb[0];
        f32 dz = ta[2] - tb[2];
        f32 len2 = ((dy * dy) + (dx * dx)) + (dz * dz);
        if (len2 < *(f32*)(arg0 + 0x10)) {
            f32 sx = ta[0] + tb[0];
            f32 sy = ta[1] + tb[1];
            f32 sz = ta[2] + tb[2];
            f32 local10[3];
            local10[0] = sx;
            local10[1] = sy;
            local10[2] = sz;
            *(f32*)(elem + 0x10) = 0.5f * local10[0];
            *(f32*)(elem + 0x14) = 0.5f * local10[1];
            *(f32*)(elem + 0x18) = 0.5f * local10[2];
            *(f32*)(elem + 0x1C) = ambient;
            *(f32*)(elem + 0x44) =
                ((dy * *(f32*)(elem + 4)) + (dx * *(f32*)(elem + 0))) +
                (dz * *(f32*)(elem + 8));
        } else {
            char* data = *(char**)(arg0 + 8);
            char* last = data + (*(s32*)(arg0 + 4) * 0x60 - 0x60);
            for (s32 o = 0; o < 0x40; o += 4) {
                *(f32*)(elem + o) = *(f32*)(last + o);
            }
            *(u8*)(elem + 0x40) = *(u8*)(last + 0x40);
            for (s32 o = 0x44; o < 0x58; o += 4) {
                *(f32*)(elem + o) = *(f32*)(last + o);
            }
            *(s32*)(elem + 0x58) = *(s32*)(last + 0x58);
            *(s32*)(elem + 0x5C) = *(s32*)(last + 0x5C);
            *(s32*)(arg0 + 4) = *(s32*)(arg0 + 4) - 1;
        }
    }
}

extern "C" void fn_1_26CD3C(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* arg4 = (char*)arg4_;
    char* body1 = *(char**)(arg1 + 0x1E0);
    char* body2 = *(char**)(arg2 + 0x1E0);
    char* points = *(char**)(body1 + 0x18);
    s32 count = *(s32*)(body1 + 0x14);
    fn_1_28EE64(arg1_);
    fn_1_28EE64(arg2_);
    f32 matA0[12];
    fn_1_2F1F24(matA0, arg2 + 0x190, arg1 + 0x150);
    f32 matE0[12];
    for (s32 i = 0; i < 12; i++) {
        matE0[i] = matA0[i];
    }
    struct List3 {
        s32 f0;
        s32 count;
        u32 data;
    };
    struct List3 list88;
    list88.f0 = 0;
    list88.count = 0;
    list88.data = 0;
    char local30[16];
    fn_1_275874(&list88, count, local30);
    s32 i = 0;
    s32 off16 = 0;
    while (i < count) {
        f32 out60[4];
        fn_1_2F1DAC(out60, matE0, points);
        points += 0x10;
        i += 1;
        char* dst = (char*)(list88.data + off16);
        off16 += 0x10;
        *(f32*)(dst + 0) = out60[0];
        *(f32*)(dst + 4) = out60[1];
        *(f32*)(dst + 8) = out60[2];
        *(f32*)(dst + 0xC) = out60[3];
    }
    struct List3 list7C;
    list7C.f0 = 0;
    list7C.count = 0;
    list7C.data = 0;
    fn_1_273AA4(&list7C, count, lbl_1_data_361D8);
    struct List3 list70;
    list70.f0 = 0;
    list70.count = 0;
    list70.data = 0;
    char local20[16];
    fn_1_275874(&list70, count, local20);
    if (((Slot9Fn*)(*(char**)body2))[9](body2, (void*)list88.data, count,
                                        (void*)list7C.data,
                                        (void*)list70.data,
                                        *(f32*)(arg0 + 0x14)) != 0) {
        UserFn userFn = *(UserFn*)(arg0 + 0xAC);
        if (userFn == 0 || userFn(arg1_, arg2_, 0) != 0) {
            if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                void* pair[2];
                pair[0] = arg1_;
                pair[1] = arg2_;
                fn_1_2632EC(arg4_, *(char**)(arg4 + 8) +
                                        *(s32*)(arg4 + 4) * 8,
                            1, pair);
            } else {
                void* pair[2];
                pair[0] = arg1_;
                pair[1] = arg2_;
                fn_1_2632EC(arg3_, *(char**)((char*)arg3_ + 8) +
                                        *(s32*)((char*)arg3_ + 4) * 8,
                            1, pair);
            }
        }
        fn_1_1DAA48(&list70, 0);
        if (list7C.data != 0) {
            fn_1_236D24((void*)list7C.data);
        }
        fn_1_1DAA48(&list88, 0);
        return;
    }
    s32 idx = 0;
    s32 off28 = 0;
    s32 off24 = 0;
    while (idx < count) {
        if (*(f32*)(list7C.data + off24) < *(f32*)(arg0 + 0x14) &&
            *(u8*)(arg1 + 0x58) == 0 && *(u8*)(arg2 + 0x58) == 0) {
            char rec[0x68];
            *(u8*)(rec + 0x40) = 0;
            *(s32*)(rec + 0x58) = -1;
            *(s32*)(rec + 0x5C) = -1;
            f32 center[4];
            fn_1_28AC68(center, arg1_, idx);
            char* srcPt = (char*)(list70.data + off28);
            f32 dist = *(f32*)(list7C.data + off24);
            *(f32*)(rec + 0x44) = dist;
            *(f32*)(rec + 0x00) = *(f32*)(srcPt + 0);
            *(f32*)(rec + 0x04) = *(f32*)(srcPt + 4);
            *(f32*)(rec + 0x08) = *(f32*)(srcPt + 8);
            *(f32*)(rec + 0x0C) = *(f32*)(srcPt + 0xC);
            fn_1_28EE64(arg2_);
            fn_1_2F1E2C(arg2 + 0x150, rec);
            f32 ambient;
            f32 p0 = dist * *(f32*)(rec + 0x00);
            f32 p1 = dist * *(f32*)(rec + 0x04);
            f32 p2 = dist * *(f32*)(rec + 0x08);
            *(f32*)(rec + 0x1C) = ambient;
            f32 q0 = center[0] - 0.5f * p0;
            f32 q1 = center[1] - 0.5f * p1;
            f32 q2 = center[2] - 0.5f * p2;
            *(f32*)(rec + 0x10) = q0;
            *(f32*)(rec + 0x14) = q1;
            *(f32*)(rec + 0x18) = q2;
            if (fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)rec, q1, q0, p2,
                            p1, p0) != 0) {
                char record[0x80];
                *(void**)(record + 0x00) = lbl_1_data_3CF0;
                *(void**)(record + 0x08) = 0;
                *(void**)(record + 0x0C) = 0;
                *(void**)(record + 0x00) = lbl_1_data_3D14;
                *(void**)(record + 0x08) = arg1_;
                *(void**)(record + 0x0C) = arg2_;
                for (s32 o = 0; o < 0x40; o += 4) {
                    *(f32*)(record + 0x10 + o) = *(f32*)(rec + o);
                }
                *(u8*)(record + 0x50) = *(u8*)(rec + 0x40);
                *(f32*)(record + 0x54) = *(f32*)(rec + 0x44);
                *(f32*)(record + 0x58) = *(f32*)(rec + 0x48);
                *(f32*)(record + 0x5C) = *(f32*)(rec + 0x4C);
                *(f32*)(record + 0x60) = *(f32*)(rec + 0x50);
                *(f32*)(record + 0x64) = *(f32*)(rec + 0x54);
                *(f32*)(record + 0x68) = *(f32*)(rec + 0x58);
                *(s32*)(record + 0x6C) = *(s32*)(rec + 0x5C);
                fn_1_274AA0(arg5_, *(char**)((char*)arg5_ + 8) +
                                    *(s32*)((char*)arg5_ + 4) * 0x80,
                            1, record, *(u8*)(rec + 0x40),
                            lbl_1_data_3D14,
                            *(f32*)(rec + 0x50), *(f32*)(rec + 0x4C),
                            *(f32*)(rec + 0x48), *(f32*)(rec + 0x44),
                            *(f32*)(rec + 0x3C), *(f32*)(rec + 0x38),
                            *(f32*)(rec + 0x34), *(f32*)(rec + 0x30),
                            *(f32*)(rec + 0x2C), *(f32*)(rec + 0x28),
                            *(f32*)(rec + 0x24), *(f32*)(rec + 0x20),
                            *(f32*)(rec + 0x1C));
                *(void**)(record + 0x00) = lbl_1_data_3D14;
                *(void**)(record + 0x00) = lbl_1_data_3CF0;
            }
        }
        idx += 1;
        off28 += 0x10;
        off24 += 4;
    }
    fn_1_1DAA48(&list70, 0);
    if (list7C.data != 0) {
        fn_1_236D24((void*)list7C.data);
    }
    fn_1_1DAA48(&list88, 0);
}
