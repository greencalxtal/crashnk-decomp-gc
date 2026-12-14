// REL unit .text 0x26A368..0x26CD3C region:
// collision dispatch: fn_1_26A368 sweep,
// fn_1_26A4D4 broadphase, fn_1_26A720 pair build,
// fn_1_26AAC4 pair flush, fn_1_26AFE4 type-pair
// switch, fn_1_26B18C callback gate (also defined
// here), fn_1_26B338/26B458/26B828/26BC08/26BF88
// per-type tests, fn_1_26B7E4/26BBC4/26C994
// deleting dtors, fn_1_26C818 record merge.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_3CF0[];
extern char lbl_1_data_3D14[];

struct List3 {
    s32 f0;
    s32 count;
    void* data;
};

struct PairKey {
    u32 lo;
    u32 hi;
};

typedef u8 (*UserFn0)(void* a, void* b, int zero);
typedef u8 (*UserFn3)(void* a, void* b, f32* c);
typedef void (*Slot10Fn)(void* self, void* list);
typedef void (*Slot10Fn4)(void* self, void* buf, void* listA, void* listB);
typedef void (*Slot2Fn)(void* self, f32* out, f32 in, f32* outA, f32* outB);

extern "C" {
void fn_1_26A368(void* arg0, u8 arg1);
void fn_1_26A4D4(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4);
void fn_1_26A720(void* arg0, void* arg1, void* arg2, s8* arg3, void* arg4);
void fn_1_26AAC4(void* arg0, void* arg1, void* arg2, void* arg3, u8 arg4);
void fn_1_26AFE4(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
u8 fn_1_26B18C(void* arg0, void* arg1, void* arg2, f32* arg3);
void fn_1_26B338(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26B458(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void* fn_1_26B7E4(void* arg0, s16 arg1);
void fn_1_26B828(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void* fn_1_26BBC4(void* arg0, s16 arg1);
void fn_1_26BC08(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26BF88(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26C818(void* arg0, f32* arg1);
void* fn_1_26C994(void* arg0, s16 arg1);
void fn_1_1DAA48(void* list, int zero);
void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, int align);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_23C304(void* obj, int zero);
void fn_1_262018(void* arg0, void* arg1, f32 ambient);
void fn_1_262238(void* arg0);
void fn_1_2623FC(void* arg0, void* list);
u8 fn_1_262B38(void* arg0, void* arg1, void* arg2);
void fn_1_263250(void** out, void* map, u32* key);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void* fn_1_26CA0C(void* out, s32 zero, u16 idx, f32 a, f32 b);
void fn_1_26CAFC(void* arg0, void* arg1, void* arg2);
void fn_1_26CD3C(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4,
                 void* arg5);
void fn_1_26D35C(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_26D928(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_26E9F4(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_26F884(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_26FB9C(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_270020(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_27089C(void* arg0, void* arg1);
void fn_1_2713A8(void* arg0, f32 f);
void fn_1_271A40(void* a, void* b, void* c, f32 f);
void fn_1_271ED4(void* a, void* b, void* c, f32 f);
void fn_1_27228C(void* a, void* b, void* c, void* d, void* e, void* f);
void fn_1_27328C(void* arg0);
void fn_1_27329C(void* list);
void fn_1_273BD4(void* list, void* pos, u32 n, void* value);
u8* fn_1_274680(void* self, u8* pos);
void fn_1_274AA0(void* list, void* end, s32 one, void* rec, u8 byte,
                 void* stamp, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5,
                 f32 f6, f32 f7, f32 f8, f32 f9, f32 f10, f32 f11,
                 f32 f12, f32 f13);
void fn_1_2759A4(void* handle, int zero);
void* fn_1_275D60(void* desc, u8* flag, void* key, u16 idx, void* arg,
                  void* arg2);
void* fn_1_276294(void* desc, u8* flag, void* key, void* arg2, u16 idx);
f32 fn_1_27CF88(void** a, void** b, f32* c, void* d);
f32 fn_1_27F04C(void* a, void* b, f32* out);
f32 fn_1_27F2D8(void* a, void* b, f32* out, u16 idx);
void fn_1_27F9A0(void* a, void* b, void* c, void* d, f32 threshold);
void fn_1_27FE84(void* a, void* b, void* c, void* d, f32 threshold);
void fn_1_28039C(void* a, void* b, void* c, void* d, f32 threshold);
f32 fn_1_27E040(void* a, void* b, f32* c, void* d, f32 f1, f32 f2, f32 f3,
                f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9, f32 f10,
                f32 f11, f32 f12);
void fn_1_28EE64(void* self);
void* fn_1_2F1758(void* self);
void fn_1_2F1E90(void* a, f32* b);
void fn_1_38298(void* vec, int flag);
void fn_1_383CC(void* vec);
void fn_80007024(void* ptr, void* ctor, void* dtor, s32 size, s32 count);
extern void fn_1_2493F0(void);
}

static inline void makeKey(PairKey* key, void* a_, void* b_) {
    s32 sgn = (s32)b_ >> 31;
    u32 hi = (u32)b_ + (u32)(sgn & 1);
    u32 carry = (hi < (u32)b_) ? 1u : 0u;
    key->lo = (u32)a_ + (u32)sgn + carry;
    key->hi = hi;
}

static inline void appendPair(void* list, void* a, void* b) {
    void* p[2];
    p[0] = a;
    p[1] = b;
    fn_1_2632EC(list,
                *(char**)((char*)list + 8) +
                    *(s32*)((char*)list + 4) * 8,
                1, p);
}

static inline void appendPairPtr(void* list, void* pair8) {
    fn_1_2632EC(list,
                *(char**)((char*)list + 8) +
                    *(s32*)((char*)list + 4) * 8,
                1, (void**)pair8);
}

static inline u8 containsPair(char* data, s32 count, void* a, void* b) {
    char* p = data;
    char* end = data + count * 8;
    while (p != end) {
        void* pa = *(void**)(p + 0);
        void* pb = *(void**)(p + 4);
        if ((pa == a && pb == b) || (pb == a && pa == b)) {
            return 1;
        }
        p += 8;
    }
    return 0;
}

static inline u8 degenerateCheck(s32 type, s32* f) {
    u8 var4 = 0;
    if (type != 2) {
        if (type < 2) {
            var4 = 0;
        } else if (type < 4) {
            if ((f[0] == f[1] && f[0] == f[2]) ||
                (f[4] == f[5] && f[4] == f[6]) ||
                ((f[0] == f[1] || f[0] == f[2] || f[1] == f[2]) &&
                 (f[4] == f[5] || f[4] == f[6] || f[5] == f[6]))) {
                var4 = 1;
            }
        }
    } else {
        if (f[0] != f[1] || f[4] != f[5]) {
            var4 = 1;
        }
    }
    return var4;
}

static inline void appendRec(void* arg5, char* rec) {
    fn_1_274AA0(arg5,
                *(char**)((char*)arg5 + 8) +
                    *(s32*)((char*)arg5 + 4) * 0x80,
                1, rec, *(u8*)(rec + 0x50), &lbl_1_data_3D14,
                *(f32*)(rec + 0x54), *(f32*)(rec + 0x58),
                *(f32*)(rec + 0x5C), *(f32*)(rec + 0x60),
                *(f32*)(rec + 0x64), *(f32*)(rec + 0x68),
                *(f32*)(rec + 0x6C), *(f32*)(rec + 0x70),
                *(f32*)(rec + 0x74), *(f32*)(rec + 0x78),
                *(f32*)(rec + 0x7C), *(f32*)(rec + 0x80),
                *(f32*)(rec + 0x84));
}

static inline void buildRecData(char* rec, char* src) {
    for (s32 w = 0; w < 16; w++) {
        *(f32*)(rec + 0x10 + w * 4) = *(f32*)(src + w * 4);
    }
    *(u8*)(rec + 0x50) = *(u8*)(src + 0x40);
    for (s32 w = 0; w < 5; w++) {
        *(f32*)(rec + 0x54 + w * 4) = *(f32*)(src + 0x44 + w * 4);
    }
    *(s32*)(rec + 0x68) = *(s32*)(src + 0x58);
    *(s32*)(rec + 0x6C) = *(s32*)(src + 0x5C);
}

extern "C" void fn_1_26A368(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    if (*(u32*)(arg0 + 0x20) != 0) {
        fn_1_383CC(arg0 + 0x44);
        fn_1_262238(arg0_);
        fn_1_27328C(arg0 + 0x1F4);
        fn_1_383CC(arg0 + 0xBC);
        fn_1_26AAC4(arg0_, arg0 + 0xEC, arg0 + 0xF8, arg0 + 0xC8, arg1);
        fn_1_383CC(arg0 + 0x44);
        fn_1_27089C(arg0_, arg0 + 0xF8);
        fn_1_26AAC4(arg0_, arg0 + 0xEC, arg0 + 0xF8, arg0 + 0xC8, arg1);
        if (*(u32*)(arg0 + 0xF0) == 0) {
            char* p = *(char**)(arg0 + 0xB8);
            while (p != *(char**)(arg0 + 0xB8) +
                            *(s32*)(arg0 + 0xB4) * 8) {
                void* oa = *(void**)(p + 0);
                void* ob = *(void**)(p + 4);
                u8 found = containsPair(*(char**)(arg0 + 0xC4),
                                        *(s32*)(arg0 + 0xC0), oa, ob);
                if (found == 0) {
                    p = (char*)fn_1_274680(arg0 + 0xB0, (u8*)p);
                } else {
                    p += 8;
                }
            }
        }
    }
}

extern "C" void fn_1_26A4D4(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_) {
    char* arg0 = (char*)arg0_;
    if (*(u32*)(arg0 + 0x20) != 0) {
        fn_1_383CC(arg0 + 0x44);
        void** items = *(void***)((char*)arg1_ + 8);
        s32 count1 = *(s32*)((char*)arg1_ + 4);
        *(u32*)(arg0 + 0x1D4) = 0;
        void** item = items;
        void** itemEnd = items + count1;
        while (item != itemEnd) {
            *(u32*)(arg0 + 0x1E0) = 0;
            void* obj = *item;
            ((Slot10Fn*)(*(char**)obj))[10](obj, arg0 + 0x1DC);
            char* inner = *(char**)(arg0 + 0x1E4);
            char* innerEnd = inner + *(s32*)(arg0 + 0x1E0) * 4;
            char* ip = inner;
            while (ip != innerEnd) {
                fn_1_23A1C8(arg0 + 0x1D0,
                            *(char**)(arg0 + 0x1D8) +
                                *(s32*)(arg0 + 0x1D4) * 4,
                            1, ip);
                ip += 4;
            }
            item += 1;
        }
        fn_1_2623FC(arg0_, arg0 + 0x1D0);
        fn_1_27328C(arg0 + 0x1F4);
        fn_1_383CC(arg0 + 0xBC);
        char* pair = *(char**)(arg0 + 0x4C);
        char* pairEnd = pair + *(s32*)(arg0 + 0x48) * 8;
        while (pair != pairEnd) {
            void* pa = *(void**)(pair + 0);
            void* pb = *(void**)(pair + 4);
            s32 prevCount = *(s32*)((char*)arg3_ + 4);
            fn_1_26AFE4(arg0_, pa, pb, arg2_, arg4_, arg3_);
            s32 nowCount = *(s32*)((char*)arg3_ + 4);
            if (nowCount > prevCount) {
                char* recEnd = *(char**)((char*)arg3_ + 8) + nowCount * 0x80;
                char* rec = recEnd - (nowCount - prevCount) * 0x80;
                while (rec != recEnd) {
                    void* ra = *(void**)(rec + 8);
                    void* rb = *(void**)(rec + 0xC);
                    f32 fa = *(f32*)(*(char*)((char*)ra + 0x18) + 0x14);
                    f32 fb = *(f32*)(*(char*)((char*)rb + 0x18) + 0x14);
                    f32 f2 = fa > fb ? fa : fb;
                    if (*(f32*)(rec + 0x54) < *(f32*)(arg0 + 0x18) * f2) {
                        if (containsPair(*(char**)((char*)arg2_ + 8),
                                         *(s32*)((char*)arg2_ + 4),
                                         ra, rb) == 0) {
                            appendPair(arg2_, ra, rb);
                        }
                    }
                    rec += 0x80;
                }
            }
            pair += 8;
        }
    }
}

extern "C" void fn_1_26A720(void* arg0_, void* arg1_, void* arg2_,
                            s8* arg3, void* arg4_) {
    char* arg0 = (char*)arg0_;
    *arg3 = 0;
    if (*(u32*)(arg0 + 0x20) != 0) {
        fn_1_383CC(arg0 + 0x44);
        List3 list1;
        list1.f0 = 0;
        list1.count = 0;
        list1.data = 0;
        ((Slot10Fn*)(*(char**)arg1_))[10](arg1_, &list1);
        List3 list2;
        list2.f0 = 0;
        list2.count = 0;
        list2.data = 0;
        ((Slot10Fn*)(*(char**)arg2_))[10](arg2_, &list2);
        u8 foundAny = 0;
        void** i1 = (void**)list1.data;
        void** i1end = i1 + list1.count;
        while (i1 != i1end) {
            void** i2 = (void**)list2.data;
            void** i2end = i2 + list2.count;
            while (i2 != i2end) {
                void* o1 = *i1;
                void* o2 = *i2;
                if (fn_1_262B38(arg0_, o1, o2) != 0) {
                    void* p0 = o1;
                    void* p1 = o2;
                    s32 k1 = *(s32*)((char*)o1 + 0x14);
                    s32 k2 = *(s32*)((char*)o2 + 0x14);
                    if (k1 < k2 ||
                        (k1 == k2 &&
                         *(u32*)((char*)o1 + 0x50) <
                             *(u32*)((char*)o2 + 0x50))) {
                        p0 = o2;
                        p1 = o1;
                    }
                    PairKey key;
                    makeKey(&key, p0, p1);
                    void* found = 0;
                    fn_1_263250(&found, arg0 + 0x50, (u32*)&key);
                    if (found == arg0 + 0x54) {
                        void* pp[2];
                        pp[0] = p0;
                        pp[1] = p1;
                        fn_1_2632EC(arg0 + 0x44,
                                    *(char**)(arg0 + 0x4C) +
                                        *(s32*)(arg0 + 0x48) * 8,
                                    1, pp);
                        foundAny = 1;
                    }
                }
                i2 += 1;
            }
            i1 += 1;
        }
        if (foundAny == 0) {
            if (list2.data != 0) {
                fn_1_236D24(list2.data);
            }
            if (list1.data != 0) {
                fn_1_236D24(list1.data);
            }
        } else {
            s32 prevCount = *(s32*)((char*)arg4_ + 4);
            fn_1_27328C(arg0 + 0x1F4);
            fn_1_383CC(arg0 + 0xBC);
            List3 listA;
            List3 listB;
            listA.f0 = 0;
            listA.count = 0;
            listA.data = 0;
            listB.f0 = 0;
            listB.count = 0;
            listB.data = 0;
            char* pair = *(char**)(arg0 + 0x4C);
            char* pairEnd = pair + *(s32*)(arg0 + 0x48) * 8;
            while (pair != pairEnd) {
                void* pa = *(void**)(pair + 0);
                void* pb = *(void**)(pair + 4);
                fn_1_26AFE4(arg0_, pa, pb, &listA, &listB, arg4_);
                s32 nowCount = *(s32*)((char*)arg4_ + 4);
                if (nowCount > prevCount) {
                    char* recEnd =
                        *(char**)((char*)arg4_ + 8) + nowCount * 0x80;
                    char* rec = recEnd - (nowCount - prevCount) * 0x80;
                    while (rec != recEnd) {
                        void* ra = *(void**)(rec + 8);
                        void* rb = *(void**)(rec + 0xC);
                        f32 fa =
                            *(f32*)(*(char*)((char*)ra + 0x18) + 0x14);
                        f32 fb =
                            *(f32*)(*(char*)((char*)rb + 0x18) + 0x14);
                        f32 f2 = fa > fb ? fa : fb;
                        if (*(f32*)(rec + 0x54) <
                            *(f32*)(arg0 + 0x18) * f2) {
                            if (containsPair((char*)listA.data,
                                             listA.count, ra, rb) == 0) {
                                appendPair(&listA, ra, rb);
                            }
                        }
                        rec += 0x80;
                    }
                }
                prevCount = nowCount;
                pair += 8;
            }
            if (listA.count != 0) {
                *arg3 = 1;
            }
            fn_1_38298(&listB, 0);
            fn_1_38298(&listA, 0);
            if (list2.data != 0) {
                fn_1_236D24(list2.data);
            }
            if (list1.data != 0) {
                fn_1_236D24(list1.data);
            }
        }
    }
}

extern "C" void fn_1_26AAC4(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, u8 arg4) {
    char* arg0 = (char*)arg0_;
    List3* arg1 = (List3*)arg1_;
    List3* arg2 = (List3*)arg2_;
    char* pair = *(char**)(arg0 + 0x4C);
    char* pairEnd = pair + *(s32*)(arg0 + 0x48) * 8;
    while (pair != pairEnd) {
        void* pa = *(void**)(pair + 0);
        void* pb = *(void**)(pair + 4);
        s32 saved2 = arg2->count;
        s32 saved1 = arg1->count;
        fn_1_26AFE4(arg0_, pa, pb, arg1_, arg3_, arg2_);
        if (arg4 != 0) {
            u8 goBlock29 = 1;
            if (arg1->count != 0) {
                if (containsPair(*(char**)(arg0 + 0xB8),
                                 *(s32*)(arg0 + 0xB4), pa, pb) != 0) {
                    if (containsPair(*(char**)(arg0 + 0xC4),
                                     *(s32*)(arg0 + 0xC0), pa, pb) == 0) {
                        appendPair(arg0 + 0xBC, pa, pb);
                    }
                    fn_1_383CC(arg1_);
                    goBlock29 = 1;
                }
            }
            if (goBlock29 != 0) {
                if (arg2->count > saved2) {
                    char* recEnd = (char*)arg2->data + arg2->count * 0x80;
                    char* rec = recEnd - (arg2->count - saved2) * 0x80;
                    while (rec != recEnd) {
                        if (*(f32*)(rec + 0x54) < *(f32*)(arg0 + 0x18)) {
                            if (containsPair(*(char**)(arg0 + 0xB8),
                                             *(s32*)(arg0 + 0xB4), pa,
                                             pb) == 0) {
                                appendPairPtr(arg1_, rec + 8);
                            } else if (containsPair(
                                           *(char**)(arg0 + 0xC4),
                                           *(s32*)(arg0 + 0xC0), pa,
                                           pb) == 0) {
                                appendPair(arg0 + 0xBC, pa, pb);
                            }
                        }
                        rec += 0x80;
                    }
                }
                if (arg1->count == 0) {
                    pair += 8;
                    continue;
                }
            }
        } else {
            if (arg1->count > saved1) {
                s32 idx = saved1;
                while (idx < arg1->count) {
                    char* item = (char*)arg1->data + idx * 8;
                    void* ia = *(void**)(item + 0);
                    void* ib = *(void**)(item + 4);
                    if (containsPair(*(char**)(arg0 + 0xB8),
                                     *(s32*)(arg0 + 0xB4), ia, ib) != 0) {
                        appendPairPtr(arg0 + 0xBC, item);
                        char* last = (char*)arg1->data + (arg1->count - 1) * 8;
                        *(void**)(item + 0) = *(void**)(last + 0);
                        *(void**)(item + 4) = *(void**)(last + 4);
                        arg1->count -= 1;
                    } else {
                        idx += 1;
                    }
                }
            }
            if (arg2->count > saved2) {
                char* recEnd = (char*)arg2->data + arg2->count * 0x80;
                char* rec = recEnd - (arg2->count - saved2) * 0x80;
                while (rec != recEnd) {
                    if (*(f32*)(rec + 0x54) < *(f32*)(arg0 + 0x18)) {
                        if (containsPair((char*)arg1->data, arg1->count, pa,
                                         pb) == 0) {
                            appendPair(arg1_, pa, pb);
                        }
                    }
                    rec += 0x80;
                }
            }
        }
        pair += 8;
    }
}

extern "C" void fn_1_26AFE4(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    s32 sum = *(s32*)((char*)arg1_ + 0x14) + *(s32*)((char*)arg2_ + 0x14);
    switch (sum) {
    case 0x8:
        fn_1_26B338(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x14:
        fn_1_26B458(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x404:
        fn_1_26D928(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x410:
        fn_1_26BC08(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x104:
        if (*(u8*)((char*)arg1_ + 0x1E4) != 0) {
            fn_1_26CD3C(arg0_, arg2_, arg1_, arg3_, arg4_, arg5_);
        }
        return;
    case 0x500:
        if (*(u8*)((char*)arg2_ + 0x1E4) != 0) {
            fn_1_26CD3C(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
            return;
        }
        fn_1_26BF88(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x800:
        fn_1_26B828(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x1004:
        fn_1_26E9F4(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x1010:
        fn_1_26F884(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x1100:
        fn_1_26D35C(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x1400:
        fn_1_26FB9C(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x2000:
        fn_1_270020(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    case 0x2010:
    case 0x3000:
    case 0x4000:
    case 0x2400:
    case 0x2100:
    case 0x2004:
        fn_1_27228C(arg0_, arg1_, arg2_, arg3_, arg4_, arg5_);
        return;
    }
}

extern "C" u8 fn_1_26B18C(void* arg0_, void* arg1_, void* arg2_,
                          f32* arg3) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    UserFn3 fn = *(UserFn3*)(arg0 + 0xAC);
    if (fn != 0 && fn(arg1_, arg2_, arg3) == 0) {
        return 0;
    }
    void* hook1 = *(void**)(arg1 + 0x5C);
    char* body1 = *(char**)(arg1 + 0x18);
    char* body2 = *(char**)(arg2 + 0x18);
    if (hook1 == 0) {
        *(f32*)((char*)arg3 + 0x48) = *(f32*)(body1 + 0x1B8);
        *(f32*)((char*)arg3 + 0x50) = *(f32*)(body1 + 0x1B4);
    } else {
        f32 sp14 = -1.0f;
        f32 sp10 = -1.0f;
        ((Slot2Fn*)(*(char**)hook1))[2](arg1_, arg3 + 0x10,
                                        *(f32*)((char*)arg3 + 0x58), &sp14,
                                        &sp10);
        *(f32*)((char*)arg3 + 0x48) =
            (sp14 == -1.0f) ? *(f32*)(body1 + 0x1B8) : sp14;
        *(f32*)((char*)arg3 + 0x50) =
            (sp10 == -1.0f) ? *(f32*)(body1 + 0x1B4) : sp10;
    }
    void* hook2 = *(void**)(arg2 + 0x5C);
    if (hook2 == 0) {
        *(f32*)((char*)arg3 + 0x4C) = *(f32*)(body2 + 0x1B8);
        *(f32*)((char*)arg3 + 0x54) = *(f32*)(body2 + 0x1B4);
    } else {
        f32 spC = -1.0f;
        f32 sp8 = -1.0f;
        ((Slot2Fn*)(*(char**)hook2))[2](arg2_, arg3 + 0x10,
                                        *(f32*)((char*)arg3 + 0x5C), &spC,
                                        &sp8);
        *(f32*)((char*)arg3 + 0x4C) =
            (spC == -1.0f) ? *(f32*)(body2 + 0x1B8) : spC;
        *(f32*)((char*)arg3 + 0x54) =
            (sp8 == -1.0f) ? *(f32*)(body2 + 0x1B4) : sp8;
    }
    return 1;
}

extern "C" void fn_1_26B338(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    (void)arg3_;
    (void)arg4_;
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    u32 t9 = *(u32*)(arg1 + 0x1EC);
    if (t9 != 0 && *(u32*)(arg2 + 0x1EC) != 0) {
        fn_1_2713A8(arg5_, *(f32*)(arg0 + 0x14));
        return;
    }
    u32 t7 = *(u32*)(arg1 + 0x1E8);
    if (t7 != 0 || *(u32*)(arg2 + 0x1E8) != 0) {
        void* var_r7 = 0;
        void* var_r10 = 0;
        if (t7 != 0 && *(u32*)(arg2 + 0x1EC) != 0) {
            var_r7 = arg1_;
            var_r10 = arg2_;
        }
        if (*(u32*)(arg2 + 0x1E8) != 0 && t9 != 0) {
            var_r7 = arg2_;
            var_r10 = arg1_;
        }
        fn_1_271ED4(var_r7, var_r10, arg5_, *(f32*)(arg0 + 0x14));
        return;
    }
    u32 t7_2 = *(u32*)(arg1 + 0x1E4);
    if (t7_2 != 0 || *(u32*)(arg2 + 0x1E4) != 0) {
        void* var_r7_2 = 0;
        void* var_r10_2 = 0;
        if (t7_2 != 0 && *(u32*)(arg2 + 0x1EC) != 0) {
            var_r7_2 = arg1_;
            var_r10_2 = arg2_;
        }
        if (*(u32*)(arg2 + 0x1E4) != 0 && t9 != 0) {
            var_r7_2 = arg2_;
            var_r10_2 = arg1_;
        }
        fn_1_271A40(var_r7_2, var_r10_2, arg5_, *(f32*)(arg0 + 0x14));
    }
}

extern "C" void fn_1_26B458(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    void* savedArg2 = arg2_;
    f32 out[24];
    *(u8*)((char*)out + 0x40) = 0;
    *(s32*)((char*)out + 0x58) = -1;
    *(s32*)((char*)out + 0x5C) = -1;
    f32 dist = fn_1_27F04C(&savedArg2, arg1_, out);
    if (dist < *(f32*)(arg0 + 0x14)) {
        if (dist < 0.0f) {
            UserFn0 fn = *(UserFn0*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    appendPair(arg4_, arg1_, arg2_);
                    return;
                }
                appendPair(arg3_, arg1_, arg2_);
            }
        } else if (*(u8*)(arg1 + 0x58) == 0) {
            if (*(u8*)(arg2 + 0x58) != 0) {
                return;
            }
            PairKey key;
            makeKey(&key, arg1_, arg2_);
            u8 flag = 0;
            char* contact =
                (char*)fn_1_276294(arg0 + 0x23C, &flag, &key, arg2_, 0);
            if (flag == 0) {
                f32 t = *(f32*)(arg0 + 0x14);
                *(f32*)(contact + 0x10) = t * t;
                *(s32*)(contact + 0xC) = 1;
                fn_1_27329C(contact);
            }
            char rec[0x90];
            *(void**)(rec + 0) = lbl_1_data_3CF0;
            *(void**)(rec + 8) = 0;
            *(void**)(rec + 0xC) = 0;
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 8) = arg1_;
            *(void**)(rec + 0xC) = arg2_;
            *(f32*)(rec + 0x10) = -out[0];
            *(f32*)(rec + 0x14) = -out[1];
            *(f32*)(rec + 0x18) = -out[2];
            for (s32 w = 0; w < 13; w++) {
                *(f32*)(rec + 0x1C + w * 4) = out[3 + w];
            }
            *(u8*)(rec + 0x50) = *(u8*)((char*)out + 0x40);
            for (s32 w = 0; w < 5; w++) {
                *(f32*)(rec + 0x54 + w * 4) = *(f32*)((char*)out + 0x44 + w * 4);
            }
            *(s32*)(rec + 0x68) = *(s32*)((char*)out + 0x58);
            *(s32*)(rec + 0x6C) = *(s32*)((char*)out + 0x5C);
            if (fn_1_26B18C(arg0_, arg2_, arg1_, (f32*)(rec + 0x10)) != 0) {
                appendRec(arg5_, rec);
                fn_1_27FE84(&savedArg2, arg1_, contact, arg5_,
                            *(f32*)(arg0 + 0x14));
            }
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 0) = lbl_1_data_3CF0;
        }
    }
}

extern "C" void* fn_1_26B7E4(void* arg0, s16 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        fn_1_236F64(arg0, 4, 0x13);
    }
    return arg0;
}

extern "C" void fn_1_26B828(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    struct SavedObj {
        void* obj;
        u16 idx;
        u16 pad;
    };
    u16 idx1 = *(u16*)(*(char**)(*(char**)(arg1 + 0x1E0) + 0x24));
    u16 idx2 = *(u16*)(*(char**)(*(char**)(arg2 + 0x1E0) + 0x24));
    SavedObj saved1;
    SavedObj saved2;
    saved1.obj = arg1_;
    saved1.idx = idx1;
    saved1.pad = 0;
    saved2.obj = arg2_;
    saved2.idx = idx2;
    saved2.pad = 0;
    f32 out[24];
    *(u8*)((char*)out + 0x40) = 0;
    *(s32*)((char*)out + 0x58) = -1;
    *(s32*)((char*)out + 0x5C) = -1;
    PairKey key;
    makeKey(&key, arg1_, arg2_);
    u8 flag = 1;
    char* contact =
        (char*)fn_1_275D60(arg0 + 0x1F4, &flag, &key, idx2, arg4_, arg5_);
    if (flag == 0) {
        *(s32*)(contact + 0x20) = 0;
        fn_1_27329C(contact + 0x24);
    }
    *(s32*)(contact + 0x20) = 0;
    f32 dist = fn_1_27CF88((void**)&saved1, (void**)&saved2, out, contact);
    if (dist < *(f32*)(arg0 + 0x14)) {
        if (dist < 0.0f) {
            UserFn0 fn = *(UserFn0*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    appendPair(arg4_, arg1_, arg2_);
                    return;
                }
                appendPair(arg3_, arg1_, arg2_);
            }
        } else if (*(u8*)(arg1 + 0x58) == 0) {
            if (*(u8*)(arg2 + 0x58) != 0) {
                return;
            }
            char rec[0x90];
            *(void**)(rec + 0) = lbl_1_data_3CF0;
            *(void**)(rec + 8) = 0;
            *(void**)(rec + 0xC) = 0;
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 8) = arg1_;
            *(void**)(rec + 0xC) = arg2_;
            buildRecData(rec, (char*)out);
            if (fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)(rec + 0x10)) != 0) {
                appendRec(arg5_, rec);
                fn_1_28039C(&saved1, &saved2, contact, arg5_,
                            *(f32*)(arg0 + 0x14));
            }
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 0) = lbl_1_data_3CF0;
        }
    }
}

extern "C" void* fn_1_26BBC4(void* arg0, s16 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        fn_1_236F64(arg0, 8, 0x13);
    }
    return arg0;
}

extern "C" void fn_1_26BC08(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    struct SavedObj {
        void* obj;
        u16 idx;
        u16 pad;
    };
    u16 idx1 = *(u16*)(*(char**)(*(char**)(arg1 + 0x1E0) + 0x24));
    SavedObj saved1;
    saved1.obj = arg1_;
    saved1.idx = idx1;
    saved1.pad = 0;
    f32 out[24];
    *(u8*)((char*)out + 0x40) = 0;
    *(s32*)((char*)out + 0x58) = -1;
    *(s32*)((char*)out + 0x5C) = -1;
    f32 dist = fn_1_27F2D8(&saved1, arg2_, out, idx1);
    if (dist < *(f32*)(arg0 + 0x14)) {
        if (dist < 0.0f) {
            UserFn0 fn = *(UserFn0*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    appendPair(arg4_, arg1_, arg2_);
                    return;
                }
                appendPair(arg3_, arg1_, arg2_);
            }
        } else if (*(u8*)(arg1 + 0x58) == 0) {
            if (*(u8*)(arg2 + 0x58) != 0) {
                return;
            }
            PairKey key;
            makeKey(&key, arg1_, arg2_);
            u8 flag = 0;
            char* contact =
                (char*)fn_1_276294(arg0 + 0x23C, &flag, &key, arg2_, 0);
            if (flag == 0) {
                f32 t = *(f32*)(arg0 + 0x14);
                *(f32*)(contact + 0x10) = t * t;
                *(s32*)(contact + 0xC) = 1;
                fn_1_27329C(contact);
            }
            char rec[0x90];
            *(void**)(rec + 0) = lbl_1_data_3CF0;
            *(void**)(rec + 8) = 0;
            *(void**)(rec + 0xC) = 0;
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 8) = arg1_;
            *(void**)(rec + 0xC) = arg2_;
            buildRecData(rec, (char*)out);
            if (fn_1_26B18C(arg0_, arg1_, arg2_, (f32*)(rec + 0x10)) != 0) {
                appendRec(arg5_, rec);
                fn_1_27F9A0(&saved1, arg2_, contact, arg5_,
                            *(f32*)(arg0 + 0x14));
            }
            *(void**)(rec + 0) = lbl_1_data_3D14;
            *(void**)(rec + 0) = lbl_1_data_3CF0;
        }
    }
}

extern "C" void fn_1_26BF88(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    f32 buf50[8];
    for (s32 i = 0; i < 8; i++) {
        buf50[i] = *(f32*)(arg1 + 0x20 + i * 4);
    }
    void* chunk = *(void**)(arg2 + 0x1E0);
    fn_1_28EE64(arg2_);
    fn_1_262018(buf50, arg2 + 0x190, 0.0f);
    List3 listA;
    List3 listB;
    listA.f0 = 0;
    listA.count = 0;
    listA.data = 0;
    listB.f0 = 0;
    listB.count = 0;
    listB.data = 0;
    ((Slot10Fn4*)(*(char**)chunk))[10](chunk, buf50, &listA, &listB);
    fn_1_28EE64(arg2_);
    {
        u32 idx = 0;
        s32 off = 0;
        while (idx < (u32)listB.count) {
            fn_1_2F1E90(arg2 + 0x150, (f32*)((char*)listB.data + off));
            off += 0x10;
            idx += 1;
        }
    }
    if (listA.count == 0) {
        fn_1_1DAA48(&listB, 0);
        fn_1_23C304(&listA, 0);
        return;
    }
    void* pairA = arg1_;
    void* pairB = arg2_;
    u16 pidx = *(u16*)(*(char**)(*(char**)(arg1 + 0x1E0) + 0x24));
    PairKey key;
    makeKey(&key, arg1_, arg2_);
    u8 flag = 0;
    char* contact =
        (char*)fn_1_276294(arg0 + 0x23C, &flag, &key, arg2_, pidx);
    if (flag == 0) {
        f32 t = *(f32*)(arg0 + 0x14);
        *(f32*)(contact + 0x10) = t * t;
        *(s32*)(contact + 0xC) = 1;
        fn_1_27329C(contact);
    }
    char bufD0[0x40];
    char buf94[0x40];
    fn_1_2F1758(bufD0);
    fn_1_28EE64(arg2_);
    fn_1_28EE64(arg1_);
    fn_1_26CAFC(contact, arg1 + 0x150, arg2 + 0x150);
    char* item = (char*)listA.data;
    char* itemEnd = item + listA.count * 6;
    f32 tri[12];
    fn_80007024(tri, (void*)&fn_1_2493F0, 0, 0x10, 3);
    char* p = item;
    for (;;) {
        if (p == itemEnd) {
            if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                fn_1_1DAA48(&listB, 0);
                fn_1_23C304(&listA, 0);
                return;
            }
            char* cdata = *(char**)(contact + 8);
            char* cend = cdata + *(s32*)(contact + 4) * 0x60;
            char* recp = cdata;
            while (recp != cend) {
                char rec[0x90];
                *(void**)(rec + 0) = lbl_1_data_3CF0;
                *(void**)(rec + 8) = 0;
                *(void**)(rec + 0xC) = 0;
                *(void**)(rec + 0) = lbl_1_data_3D14;
                *(void**)(rec + 8) = arg1_;
                *(void**)(rec + 0xC) = arg2_;
                buildRecData(rec, recp);
                appendRec(arg5_, rec);
                *(void**)(rec + 0) = lbl_1_data_3D14;
                recp += 0x60;
                *(void**)(rec + 0) = lbl_1_data_3CF0;
            }
            fn_1_1DAA48(&listB, 0);
            fn_1_23C304(&listA, 0);
            return;
        }
        char* srcB = (char*)listB.data;
        s16 i0 = *(s16*)(p + 0);
        s16 i2 = *(s16*)(p + 2);
        s16 i4 = *(s16*)(p + 4);
        for (s32 w = 0; w < 4; w++) {
            tri[w] = *(f32*)(srcB + ((i0 * 0x10) & 0xFFFF0) + w * 4);
            tri[4 + w] = *(f32*)(srcB + ((i2 * 0x10) & 0xFFFF0) + w * 4);
            tri[8 + w] = *(f32*)(srcB + ((i4 * 0x10) & 0xFFFF0) + w * 4);
        }
        char out70[0x40];
        fn_1_26CA0C(out70, 0, 0, 0.0f, 0.0f);
        f32 out210[24];
        *(u8*)((char*)out210 + 0x40) = 0;
        *(s32*)((char*)out210 + 0x58) = -1;
        *(s32*)((char*)out210 + 0x5C) = -1;
        f32* triPtr = tri;
        struct PairRef {
            void* a;
            u16 idx;
            u16 pad;
        };
        PairRef pairRef;
        pairRef.a = pairA;
        pairRef.idx = pidx;
        pairRef.pad = 0;
        f32 dist = fn_1_27E040(&pairRef, &triPtr, out210, out70, 0.0f,
                              tri[10], tri[9], tri[8], tri[7], tri[6],
                              tri[5], tri[4], tri[3], tri[2], tri[1],
                              tri[0]);
        if (dist < 0.0f) {
            UserFn0 fn = *(UserFn0*)(arg0 + 0xAC);
            if (fn == 0 || fn(arg1_, arg2_, 0) != 0) {
                if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                    appendPair(arg4_, arg1_, arg2_);
                } else {
                    appendPair(arg3_, arg1_, arg2_);
                }
            }
            fn_1_2759A4(buf94, 0);
            fn_1_1DAA48(&listB, 0);
            fn_1_23C304(&listA, 0);
            return;
        }
        if (dist < *(f32*)(arg0 + 0x14)) {
            if (*(u8*)(arg1 + 0x58) != 0 || *(u8*)(arg2 + 0x58) != 0) {
                fn_1_2759A4(buf94, 0);
            } else {
                fn_1_28EE64(arg2_);
                fn_1_2F1E90(arg2 + 0x190, &out210[12]);
                if (fn_1_26B18C(arg0_, arg1_, arg2_, out210) != 0) {
                    u8 var4 = degenerateCheck(*(s32*)(out70 + 0x20),
                                              (s32*)out70);
                    if (var4 != 0) {
                        fn_1_26C818(contact, out210);
                    } else {
                        char rec[0x90];
                        *(void**)(rec + 0) = lbl_1_data_3CF0;
                        *(void**)(rec + 8) = 0;
                        *(void**)(rec + 0xC) = 0;
                        *(void**)(rec + 0) = lbl_1_data_3D14;
                        *(void**)(rec + 8) = arg1_;
                        *(void**)(rec + 0xC) = arg2_;
                        buildRecData(rec, (char*)out210);
                        appendRec(arg5_, rec);
                        *(void**)(rec + 0) = lbl_1_data_3D14;
                        *(void**)(rec + 0) = lbl_1_data_3CF0;
                    }
                }
                fn_1_2759A4(buf94, 0);
            }
        } else {
            fn_1_2759A4(buf94, 0);
        }
        p += 6;
    }
}

extern "C" void fn_1_26C818(void* arg0_, f32* arg1) {
    char* arg0 = (char*)arg0_;
    char* rec = *(char**)(arg0 + 8);
    char* recEnd = rec + *(s32*)(arg0 + 4) * 0x60;
    char* p = rec;
    while (p != recEnd) {
        f32 dz = *(f32*)(p + 0x18) - arg1[6];
        f32 dx = *(f32*)(p + 0x10) - arg1[4];
        f32 dy = *(f32*)(p + 0x14) - arg1[5];
        f32 dot = (arg1[2] * *(f32*)(p + 8)) +
                  ((arg1[0] * *(f32*)(p + 0)) + (arg1[1] * *(f32*)(p + 4)));
        f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
        if (len2 < *(f32*)(arg0 + 0x10) && dot > 0.8f) {
            for (s32 w = 0; w < 16; w++) {
                *(f32*)(p + w * 4) = arg1[w];
            }
            *(u8*)(p + 0x40) = *(u8*)((char*)arg1 + 0x40);
            *(f32*)(p + 0x44) = arg1[17];
            *(f32*)(p + 0x48) = arg1[18];
            *(f32*)(p + 0x4C) = arg1[19];
            *(f32*)(p + 0x50) = arg1[20];
            *(f32*)(p + 0x54) = arg1[21];
            *(s32*)(p + 0x68) = *(s32*)((char*)arg1 + 0x58);
            *(s32*)(p + 0x6C) = *(s32*)((char*)arg1 + 0x5C);
            return;
        }
        p += 0x60;
    }
    fn_1_273BD4(arg0_, recEnd, 1, 0);
}

extern "C" void* fn_1_26C994(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        fn_1_2759A4(arg0 + 0x24, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, 0x30, 0x13);
        }
    }
    return arg0_;
}
