// Cut from the unit at 0x270D60: only .text 0x271778..0x271A04; the rest of that
// range is owned by other units.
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

extern "C" void fn_1_270D60(void* arg0_, void* pair_);

extern "C" s32 fn_1_270E04(void* arg0, void* arg1, void* arg2,
                           s32 mode);

extern "C" void fn_1_270E34(void* arg0_);

extern "C" void fn_1_270EF8(void* arg0_, void* arg1);

extern "C" void* fn_1_271210(void* arg0, s16 arg1);

extern "C" void fn_1_271294(void* arg0_, void* arg1);

extern "C" s32 fn_1_2713A8(void* arg0, void* arg1_, void* arg2_,
                           void* list3, void* list4_, f32 tol);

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
