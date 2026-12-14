// REL unit .text 0x270D60..0x271A04 region:
// fn_1_270D60 pair-list append-if-absent at arg0+0xB0,
// fn_1_270E04 unregister dispatch on 4th arg == 1,
// fn_1_270E34 pair-list clear + flagged pair copy to
// arg0+0xE0, fn_1_270EF8 sorted pair-list merge diff
// emitting stamp records (vt chain 3CF0/3CFC/36244/
// 36238, rodata words 1B400/1B408/1B40C) through slot
// 0xC, then fn_1_253D54 into arg0+0xD4,
// fn_1_271210 deleting dtor (vt chain at +0),
// fn_1_271294 emit 0x80 records at arg0+0x100 through
// slot 0xC, fn_1_2713A8 triangle-pair test with
// fn_1_27261C candidates and fn_1_2685E4 distance,
// fn_1_271778 tree descent appending leaves.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_36238[];
extern char lbl_1_data_36244[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3CFC[];
extern char lbl_1_data_3D08[];
extern char lbl_1_data_3D14[];
extern char lbl_1_rodata_1A8F0[];
extern char lbl_1_rodata_1A8F8[];
extern char lbl_1_rodata_1A918[];
extern char lbl_1_rodata_1B400[];
extern char lbl_1_rodata_1B404[];
extern char lbl_1_rodata_1B408[];
extern char lbl_1_rodata_1B40C[];

// Slot 0xC call: retail leaves the pair words in r5/r6
// (loaded for the stamp stores), pass them through.
typedef void (*SlotCFn)(void* self, void* stamp, void* word0,
                        void* word1);

struct Stamp18 {
    void* vt;    // 0x00
    void* pad4;  // 0x04
    void* w;     // 0x08
    void* a;     // 0x0C
    void* b;     // 0x10
    s32 flag;    // 0x14
};

struct Stamp40 {
    void* vt;       // 0x00
    void* pad4;     // 0x04
    void* w;        // 0x08
    void* rec;      // 0x0C
    void* w0;       // 0x10
    void* w1;       // 0x14
    void* pad18;    // 0x18
    void* pad1C;    // 0x1C
    f32 f20;        // 0x20
    f32 f24;        // 0x24
    f32 f28;        // 0x28
    f32 f2C;        // 0x2C
    f32 f10;        // 0x30
    f32 f14;        // 0x34
    f32 f18;        // 0x38
    f32 f1C;        // 0x3C
};

extern "C" {
void fn_1_270D60(void* arg0, void* pair);
s32 fn_1_270E04(void* arg0, void* arg1, void* arg2, s32 mode);
void fn_1_270E34(void* arg0);
void fn_1_270EF8(void* arg0, void* arg1);
void* fn_1_271210(void* arg0, s16 arg1);
void fn_1_271294(void* arg0, void* arg1);
s32 fn_1_2713A8(void* arg0, void* arg1, void* arg2, void* list3,
                void* list4, f32 tol);
void fn_1_271778(void* arg0, void* node, void* mat, void* list3,
                 void* list4, f32 tol);

void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, s32 align);
void fn_1_236A84(void* listObj, s32 n, s32 elem);
void fn_1_23A1C8(void* vec, void* pos, u32 n, void* value);
void fn_1_253D54(void* list, void* begin, void* end, void* spare);
f32 fn_1_2685E4(void* arg0, void* arg1, void* arg2, void* arg3,
                void* arg4, void* arg5, void* arg6, f32 ambient);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_2632EC(void* list, void* end, s32 one, void* item);
void fn_1_2698A4(void* arg0, void* arg1);
void fn_1_27261C(void* arg0, void* arg1, void* a, void* b, void* c,
                 f32 tol);
void fn_1_2734DC(void* first, void* last);
void fn_1_2736D4(void* list, void* endA, void* beginB, void* endB,
                 u8* flag);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec);
void fn_1_28EE64(void* self);
u8 fn_1_2AC288(void* out, void* arg0, void* mat, void* node,
               void* tol);
void fn_1_2AEAE4(void* out, void* arg0, void* mat, void* node,
                 void* tol, void* list);
void fn_1_2F1884(void* out, void* src);
void fn_1_2F1F24(void* out, void* a, void* b);
void fn_1_383CC(void* vec);
}

static inline int pairEq(u32* a, u32* b) {
    return (a[0] == b[0] && a[1] == b[1]) ||
           (a[1] == b[0] && a[0] == b[1]);
}

extern "C" void fn_1_270D60(void* arg0_, void* pair_) {
    char* arg0 = (char*)arg0_;
    u32* pair = (u32*)pair_;
    u32* p = *(u32**)(arg0 + 0xB8);
    u32* end = p + *(s32*)(arg0 + 0xB4) * 2;
    while (p != end) {
        if (pairEq(p, pair)) {
            return;
        }
        p += 2;
    }
    fn_1_2632EC(arg0 + 0xB0, end, 1, pair_);
}

extern "C" s32 fn_1_270E04(void* arg0, void* arg1, void* arg2,
                           s32 mode) {
    (void)arg2;
    if (mode == 1) {
        fn_1_2698A4(arg0, arg1);
    }
    return 0;
}

extern "C" void fn_1_270E34(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_383CC(arg0 + 0xE0);
    u32* p = *(u32**)(arg0 + 0xD0);
    u32* end = p + *(s32*)(arg0 + 0xCC) * 2;
    while (p != end) {
        void* obj0 = *(void**)(p + 0);
        void* obj1 = *(void**)(p + 1);
        u8 byte0 = *(u8*)((char*)*(char**)((char*)obj0 + 0x18) + 0x18);
        u8 byte1 = *(u8*)((char*)*(char**)((char*)obj1 + 0x18) + 0x18);
        if ((byte0 & 0x40) == 0 && (byte1 & 0x40) == 0) {
            fn_1_2632EC(arg0 + 0xE0,
                        *(char**)(arg0 + 0xE8) +
                            *(s32*)(arg0 + 0xE4) * 8,
                        1, p);
        }
        p += 2;
    }
    fn_1_383CC(arg0 + 0xC8);
}

extern "C" void fn_1_270EF8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 flag;
    fn_1_2736D4(arg0 + 0xC8,
                *(char**)(arg0 + 0xD0) + *(s32*)(arg0 + 0xCC) * 8,
                *(void**)(arg0 + 0xE8),
                *(char**)(arg0 + 0xE8) + *(s32*)(arg0 + 0xE4) * 8,
                &flag);
    fn_1_2734DC(*(void**)(arg0 + 0xD0),
                *(char**)(arg0 + 0xD0) + *(s32*)(arg0 + 0xCC) * 8);
    u32* a = *(u32**)(arg0 + 0xD0);
    u32* aEnd = a + *(s32*)(arg0 + 0xCC) * 2;
    u32* b = *(u32**)(arg0 + 0xDC);
    u32* bEnd = b + *(s32*)(arg0 + 0xD8) * 2;
    void* w400 = *(void**)lbl_1_rodata_1B400;
    void* w408 = *(void**)lbl_1_rodata_1B408;
    void* w40C = *(void**)lbl_1_rodata_1B40C;
    Stamp18 stampA;
    Stamp18 stampB;
outer:
    if (a != aEnd || b != bEnd) {
        Stamp18* stamp;
        u32* emit;
        s32 emitFlag;
    emitA:
        if (a == aEnd) {
            goto checkB;
        }
        if (b == bEnd) {
            goto doEmitA;
        }
        if (!(a[0] == b[0] && a[1] == b[1])) {
            goto doEmitA;
        }
        goto checkB;
    checkB:
        if (b == bEnd) {
            goto pairCheck;
        }
        if (a == aEnd) {
            goto doEmitB;
        }
        if (!(b[0] == a[0] && b[1] == a[1])) {
            goto doEmitB;
        }
        goto pairCheck;
    pairCheck:
        if (a == aEnd || b == bEnd) {
            goto outer;
        }
        if (pairEq(a, b)) {
            a += 2;
            b += 2;
            goto pairCheck;
        }
        goto outer;
    doEmitA:
        emit = a;
        emitFlag = 0;
        stamp = &stampA;
        goto doEmit;
    doEmitB:
        emit = b;
        emitFlag = 1;
        stamp = &stampB;
    doEmit:
        stamp->vt = lbl_1_data_3CF0;
        stamp->vt = lbl_1_data_3CFC;
        stamp->w = w400;
        stamp->vt = lbl_1_data_36244;
        stamp->w = w408;
        stamp->a = *(void**)(emit + 0);
        stamp->b = *(void**)(emit + 1);
        stamp->vt = lbl_1_data_36238;
        stamp->flag = emitFlag;
        stamp->w = w40C;
        ((SlotCFn*)(*(char**)arg1))[3](arg1, stamp, stamp->a,
                                        stamp->b);
        stamp->vt = lbl_1_data_36238;
        if (emitFlag == 0) {
            a += 2;
        } else {
            b += 2;
        }
        stamp->vt = lbl_1_data_36244;
        stamp->vt = lbl_1_data_3CFC;
        stamp->vt = lbl_1_data_3CF0;
        goto outer;
    }
    if (arg0 + 0xD4 != arg0 + 0xC8) {
        u8 flag2;
        u8 spare;
        flag2 = spare;
        fn_1_253D54(arg0 + 0xD4, *(void**)(arg0 + 0xD0),
                    *(char**)(arg0 + 0xD0) +
                        *(s32*)(arg0 + 0xCC) * 8,
                    &flag2);
    }
}

extern "C" void* fn_1_271210(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = lbl_1_data_36238;
        *(void**)arg0 = lbl_1_data_36244;
        *(void**)arg0 = lbl_1_data_3CFC;
        *(void**)arg0 = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32*)((char*)arg0 + 4), 0x10);
        }
    }
    return arg0;
}

extern "C" void fn_1_271294(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* p = *(char**)(arg0 + 0x100);
    char* end = p + *(s32*)(arg0 + 0xFC) * 0x80;
    void* w400 = *(void**)lbl_1_rodata_1B400;
    void* w404 = *(void**)lbl_1_rodata_1B404;
    while (p != end) {
        Stamp40 s;
        s.vt = lbl_1_data_3CF0;
        s.vt = lbl_1_data_3CFC;
        s.w = w400;
        s.vt = lbl_1_data_3D08;
        s.rec = p;
        s.w0 = *(void**)(p + 8);
        s.w1 = *(void**)(p + 0xC);
        s.f20 = *(f32*)(p + 0x20);
        s.f24 = *(f32*)(p + 0x24);
        s.f28 = *(f32*)(p + 0x28);
        s.f2C = *(f32*)(p + 0x2C);
        s.f10 = *(f32*)(p + 0x10);
        s.f14 = *(f32*)(p + 0x14);
        s.f18 = *(f32*)(p + 0x18);
        s.f1C = *(f32*)(p + 0x1C);
        s.w = w404;
        ((SlotCFn*)(*(char**)arg1))[3](arg1, &s, s.w1, s.w0);
        s.vt = lbl_1_data_3D08;
        p += 0x80;
        s.vt = lbl_1_data_3CFC;
        s.vt = lbl_1_data_3CF0;
    }
}

extern "C" s32 fn_1_2713A8(void* arg0, void* arg1_, void* arg2_,
                           void* list3, void* list4_, f32 tol) {
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* list4 = (char*)list4_;
    char rec[0x80];
    char out30[0x18];
    char xf50[0x40];
    char xf90[0x40];
    void** buf38;
    void** buf44;
    s32 count40;
    void* w400 = *(void**)lbl_1_rodata_1B400;
    (void)w400;
    *(void**)rec = lbl_1_data_3CF0;
    *(void**)(rec + 8) = 0;
    *(void**)(rec + 0xC) = 0;
    *(void**)rec = lbl_1_data_3D14;
    *(u8*)(rec + 0x50) = 0;
    *(s32*)(rec + 0x68) = -1;
    *(s32*)(rec + 0x6C) = -1;
    *(void**)(rec + 8) = arg1_;
    *(void**)(rec + 0xC) = arg2_;
    *(void**)(out30 + 0) = 0;
    *(void**)(out30 + 4) = 0;
    *(void**)(out30 + 8) = 0;
    *(void**)(out30 + 0xC) = 0;
    *(void**)(out30 + 0x10) = 0;
    *(void**)(out30 + 0x14) = 0;
    buf38 = *(void***)(out30 + 8);
    buf44 = *(void***)(out30 + 0x14);
    count40 = *(s32*)(out30 + 0x10);
    (void)buf38;
    (void)buf44;
    (void)count40;
    if (*(void**)(arg1 + 0x1EC) == 0 ||
        *(void**)(arg2 + 0x1EC) == 0) {
        if (*(void**)(out30 + 8) != 0) {
            fn_1_236D24(*(void**)(out30 + 8));
        }
        if (*(void**)(out30 + 0x14) != 0) {
            fn_1_236D24(*(void**)(out30 + 0x14));
        }
        *(void**)rec = lbl_1_data_3D14;
        *(void**)rec = lbl_1_data_3CF0;
        return 0;
    }
    fn_1_28EE64(arg2_);
    fn_1_28EE64(arg1_);
    fn_1_2F1884((f32*)xf50, arg1 + 0x150);
    fn_1_2F1F24((f32*)xf90, xf50, arg2 + 0x150);
    fn_1_27261C(*(void**)(arg1 + 0x1EC), *(void**)(arg2 + 0x1EC),
                xf90, out30 + 0xC, out30, 0.5f * tol);
    {
        f32 thresh = *(f32*)lbl_1_rodata_1A918 * (tol * tol);
        f32 negOne = *(f32*)lbl_1_rodata_1A8F0;
        void* pair[2];
        s32 i;
        s32 off;
        for (i = 0, off = 0; i < *(s32*)(out30 + 0x10); i++, off += 4) {
            void* baseA = *(void**)(out30 + 0x14);
            void* baseB = *(void**)(out30 + 8);
            char* mesh2 = *(char**)(arg2 + 0x1E0);
            char* mesh1 = *(char**)(arg1 + 0x1E0);
            s32 idxB = *(s32*)((char*)baseA + off);
            s32 idxA = *(s32*)((char*)baseB + off);
            *(s32*)(rec + 0x68) =
                (idxB - *(s32*)(mesh2 + 0x24)) / 6;
            *(s32*)(rec + 0x6C) =
                (idxA - *(s32*)(mesh1 + 0x24)) / 6;
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            {
                f32 dist = fn_1_2685E4(
                    rec, *(void**)(mesh1 + 0x18), baseA,
                    *(void**)(mesh2 + 0x18), baseB, arg1 + 0x150,
                    arg2 + 0x150, *(f32*)lbl_1_rodata_1A918);
                if (dist == negOne) {
                    pair[0] = arg1_;
                    pair[1] = arg2_;
                    fn_1_2632EC(list3,
                                *(char**)((char*)list3 + 8) +
                                    *(s32*)((char*)list3 + 4) * 8,
                                1, pair);
                    if (*(void**)(out30 + 8) != 0) {
                        fn_1_236D24(*(void**)(out30 + 8));
                    }
                    if (*(void**)(out30 + 0x14) != 0) {
                        fn_1_236D24(*(void**)(out30 + 0x14));
                    }
                    *(void**)rec = lbl_1_data_3D14;
                    *(void**)rec = lbl_1_data_3CF0;
                    return 1;
                }
                if (dist < tol && *(u8*)(arg1 + 0x58) == 0 &&
                    *(u8*)(arg2 + 0x58) == 0) {
                    s32 found = 1;
                    char* q = *(char**)(list4 + 8);
                    char* qEnd = q + *(s32*)(list4 + 4) * 0x80;
                    f32 cx = *(f32*)(rec + 0x20);
                    f32 cy = *(f32*)(rec + 0x24);
                    f32 cz = *(f32*)(rec + 0x28);
                    while (q != qEnd) {
                        f32 dx = *(f32*)(q + 0x24) - cy;
                        f32 dy = *(f32*)(q + 0x20) - cx;
                        f32 dz = *(f32*)(q + 0x28) - cz;
                        f32 local[3];
                        local[0] = dy;
                        local[1] = dx;
                        local[2] = dz;
                        if ((dz * dz) + ((dy * dy) + (dx * dx)) <
                            thresh) {
                            found = 0;
                            break;
                        }
                        q += 0x80;
                    }
                    if (found != 0 &&
                        fn_1_26B18C(arg0, arg1_, arg2_,
                                    rec + 0x10) != 0) {
                        fn_1_274AA0(list4_,
                                    *(char**)(list4 + 8) +
                                        *(s32*)(list4 + 4) * 0x80,
                                    1, rec);
                    }
                }
            }
        }
    }
    if (*(void**)(out30 + 8) != 0) {
        fn_1_236D24(*(void**)(out30 + 8));
    }
    if (*(void**)(out30 + 0x14) != 0) {
        fn_1_236D24(*(void**)(out30 + 0x14));
    }
    *(void**)rec = lbl_1_data_3D14;
    *(void**)rec = lbl_1_data_3CF0;
    return 1;
}

extern "C" void fn_1_271778(void* arg0, void* node_, void* mat,
                            void* list3, void* list4_, f32 tol) {
    char* node = (char*)node_;
    char* list3c = (char*)list3;
    char* list4 = (char*)list4_;
    f32 tolCopy = tol;
    struct ListBuf {
        void* ptr;
        s32 count;
        s32 size;
        char items[0x400];
    };
    ListBuf listBuf;
    char* list140 = (char*)&listBuf;
    char bigF0[0x50];
    char bigA0[0x50];
    *(void**)(list140 + 0) = listBuf.items;
    *(s32*)(list140 + 4) = 0;
    *(s32*)(list140 + 8) = (s32)0x80000080;
    if (!(*(void**)node == 0 && *(void**)(node + 4) == 0)) {
        if (fn_1_2AC288(bigF0, arg0, mat, node + 0x20, &tolCopy) ==
            0) {
            if ((*(s32*)(list140 + 8) & (s32)0x80000000) == 0) {
                fn_1_236F64(*(void**)(list140 + 0),
                            *(s32*)(list140 + 8) * 8, 4);
            }
            return;
        }
    } else {
        fn_1_2AEAE4(bigA0, arg0, mat, node + 0x20, &tolCopy,
                    list140);
        if (*(s32*)(list140 + 4) == 0) {
            if ((*(s32*)(list140 + 8) & (s32)0x80000000) == 0) {
                fn_1_236F64(*(void**)(list140 + 0),
                            *(s32*)(list140 + 8) * 8, 4);
            }
            return;
        }
    }
    {
        void* left = *(void**)node;
        int isLeaf = (left == 0 && *(void**)(node + 4) == 0);
        if (isLeaf) {
            void* val70 = *(void**)(node + 0x70);
            s32 i;
            s32 byteOff = 0;
            for (i = 0; i < *(s32*)(list140 + 4); i++) {
                char* item = *(char**)(list140 + 0) + byteOff;
                if (*(s32*)(list3c + 4) ==
                    (*(s32*)(list3c + 8) & 0x7FFFFFFF)) {
                    s32 grow = *(s32*)(list3c + 4);
                    fn_1_236A84(list3, grow != 0 ? grow * 2 : 1, 8);
                }
                {
                    char* dst = *(char**)(list3c + 0) +
                                *(s32*)(list3c + 4) * 8;
                    *(s32*)(list3c + 4) = *(s32*)(list3c + 4) + 1;
                    *(void**)(dst + 0) = *(void**)(item + 0);
                    *(void**)(dst + 4) = *(void**)(item + 4);
                }
                {
                    void* v = val70;
                    fn_1_23A1C8(list4_,
                                *(char**)(list4 + 8) +
                                    *(s32*)(list4 + 4) * 4,
                                1, &v);
                }
                byteOff += 8;
            }
        } else {
            void* right;
            if (left != 0) {
                char xf60[0x40];
                fn_1_2F1F24(xf60, mat, (char*)left + 0x80);
                fn_1_271778(arg0, left, xf60, list3, list4_, tolCopy);
            }
            right = *(void**)(node + 4);
            if (right != 0) {
                char xf20[0x40];
                fn_1_2F1F24(xf20, mat, (char*)right + 0x80);
                fn_1_271778(arg0, right, xf20, list3, list4_,
                            tolCopy);
            }
        }
    }
    if ((*(s32*)(list140 + 8) & (s32)0x80000000) == 0) {
        fn_1_236F64(*(void**)(list140 + 0), *(s32*)(list140 + 8) * 8,
                    4);
    }
}
