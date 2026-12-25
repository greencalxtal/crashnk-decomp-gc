// Only .text 0x26AFE4..0x26B18C; the neighbours live in other units.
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
u8 fn_1_2713A8(void* world, void* a, void* b, void* pairs, void* contacts,
               f32 tolerance);
u8 fn_1_271A40(void* world, void* a, void* b, void* pairs, void* contacts,
               f32 tolerance);
u8 fn_1_271ED4(void* world, void* a, void* b, void* pairs, void* contacts,
               f32 tolerance);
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

extern "C" void fn_1_26A368(void* arg0_, u8 arg1);

extern "C" void fn_1_26A4D4(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_);

extern "C" void fn_1_26A720(void* arg0_, void* arg1_, void* arg2_,
                            s8* arg3, void* arg4_);

extern "C" void fn_1_26AAC4(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, u8 arg4);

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
                          f32* arg3);

extern "C" void fn_1_26B338(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);

extern "C" void fn_1_26B458(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);

extern "C" void* fn_1_26B7E4(void* arg0, s16 arg1);

extern "C" void fn_1_26B828(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);

extern "C" void* fn_1_26BBC4(void* arg0, s16 arg1);

extern "C" void fn_1_26BC08(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);

extern "C" void fn_1_26BF88(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_, void* arg4_, void* arg5_);

extern "C" void fn_1_26C818(void* arg0_, f32* arg1);

extern "C" void* fn_1_26C994(void* arg0_, s16 arg1);
