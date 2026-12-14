// REL unit .text 0x252AD4..0x253160: fn_1_252AD4
// subspace validation (fn_1_23FA88 lbl_1_rodata_195EC dump,
// fn_1_2418B4, gravity length from fn_1_2AA8D0 vec via
// sqrtApprox with <4.0/>20.0 warnings, slot-9 calls on
// +0xF4 and both object arrays, RigidBodyCollection
// name-duplicate scan with fn_1_239428/fn_1_23A1C8
// append and fn_1_23939C report buffers, then the
// interpenetration pass over fn_1_254570 pair list
// with slot-15 lookups); fn_1_2530DC first-match
// slot-14 search over the +0x100 array.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern char lbl_1_rodata_195EC[];
extern char lbl_1_rodata_1961C[];
extern char lbl_1_rodata_1965C[];
extern char lbl_1_rodata_19698[];
extern char lbl_1_rodata_196AC[];
extern char lbl_1_rodata_196F4[];
extern char lbl_1_rodata_19740[];
extern char lbl_1_rodata_1978C[];
extern char lbl_1_rodata_1979C[];
extern char lbl_1_rodata_197BC[];
extern char lbl_1_rodata_197E4[];

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

typedef void (*Slot9Fn)(void* self, void* arg);
typedef void* (*Slot15Fn)(void* self, void* key);
typedef void* (*Slot7Fn)(void* self);
typedef u32 (*Slot14Fn)(void* self, s32 arg);

extern "C" {
s32 fn_1_252AD4(void* arg0, void* arg1);
u32 fn_1_2530DC(void* arg0, s32 arg1);
void fn_1_23FA88(void* arg1, const char* title, void* thing);
void fn_1_2418B4(void* arg0, void* arg1);
f32* fn_1_2AA8D0(void* self);
void fn_1_23F88C(void* arg1, const char* msg);
s32 fn_1_239428(const char* a, const char* b);
void fn_1_23939C(char* out, const char* fmt, ...);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_236D24(void* ptr);
u8 fn_1_23FA04(void* arg1);
void* fn_1_27B30C(void* self);
void fn_1_253D54(void* list, void* begin, void* end, void* out);
void fn_1_254570(void* pairlist, void** a, void** b);
void fn_1_254464(void* out, void* pairlist, void* key);
void fn_1_254040(void* pairlist, void* node);
void fn_1_23A7E4(void** iter);
void fn_1_38298(void* list, int zero);
}

struct List58 {
    s32 f0;
    u32 count;
    u32 data;
};

struct Res {
    u32 w;
    u8 b;
};

extern "C" s32 fn_1_252AD4(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1_, lbl_1_rodata_195EC, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1_);
    f32* vec = fn_1_2AA8D0(*(void**)(arg0 + 0x124));
    f32 len2 = ((vec[0] * vec[0]) + (vec[1] * vec[1])) + (vec[2] * vec[2]);
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (len2 < 0.0f) {
        len = __float_nan;
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    if (len < 4.0f) {
        fn_1_23F88C(arg1_, lbl_1_rodata_1961C);
    }
    if (len > 20.0f) {
        fn_1_23F88C(arg1_, lbl_1_rodata_1965C);
    }
    void* objF4 = *(void**)(arg0 + 0xF4);
    ((Slot9Fn*)(*(char**)objF4))[9](objF4, arg1_);
    struct List58 nameList;
    nameList.f0 = 0;
    nameList.count = 0;
    nameList.data = 0;
    u8 dupFlag = 0;
    u8 anyDup = 0;
    void** collPtr = *(void***)(arg0 + 0x100);
    char fmtbuf1[200];
    while (collPtr < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
        char* coll = (char*)*collPtr;
        ((Slot9Fn*)(*(char**)coll))[9](coll, arg1_);
        void* collName = ((Slot7Fn*)(*(char**)coll))[7](coll);
        if (fn_1_239428(lbl_1_rodata_19698, (const char*)collName) == 0) {
            s32 itemOff = 0;
            for (s32 i = 0; i < *(s32*)(coll + 0xF8); i++) {
                void** items = *(void***)(coll + 0xFC);
                char* item = (char*)items[itemOff / 4];
                s32 jOff = 0;
                for (u32 j = 0; j < nameList.count; j++) {
                    char* other = (char*)(nameList.data + jOff);
                    if (fn_1_239428(*(char**)(item + 0x14),
                                    *(char**)other) == 0) {
                        fn_1_23939C(fmtbuf1, lbl_1_rodata_196AC, *(char**)other);
                        fn_1_23F88C(arg1_, fmtbuf1);
                        dupFlag = 1;
                        anyDup = 1;
                    }
                    jOff += 4;
                }
                if (dupFlag == 0) {
                    void* nameLocal = *(void**)(item + 0x14);
                    fn_1_23A1C8(&nameList,
                                (void*)(nameList.data + nameList.count * 4),
                                1, &nameLocal);
                } else {
                    dupFlag = 0;
                }
                itemOff += 4;
            }
        }
        if (anyDup != 0) {
            fn_1_23F88C(arg1_, lbl_1_rodata_196F4);
            fn_1_23F88C(arg1_, lbl_1_rodata_19740);
            fn_1_23F88C(arg1_, lbl_1_rodata_1978C);
        }
        collPtr++;
    }
    void** ptr2 = *(void***)(arg0 + 0x10C);
    while (ptr2 < *(void***)(arg0 + 0x10C) + *(s32*)(arg0 + 0x108)) {
        char* obj = (char*)*ptr2;
        ((Slot9Fn*)(*(char**)obj))[9](obj, arg1_);
        ptr2++;
    }
    char* gravObj = *(char**)(arg0 + 0x124);
    u8 reported = 0;
    struct List58 list58;
    list58.f0 = 0;
    list58.count = 0;
    list58.data = 0;
    u32 slot10res = ((Slot14Fn*)(*(char**)gravObj))[10](gravObj, 0);
    if ((slot10res & 0xFF) != 0) {
        void* field70 = *(void**)(gravObj + 0x70);
        if (field70 != 0) {
            void* res = fn_1_27B30C(field70);
            if ((void*)&list58 != res) {
                char out10[16];
                out10[0] = out10[4];
                fn_1_253D54(&list58, *(void**)((char*)res + 8),
                            (char*)*(void**)((char*)res + 8) +
                                *(s32*)((char*)res + 4) * 8,
                            out10);
            }
        }
        char pairlist[0x10];
        void* tmp8;
        void* tmpC;
        fn_1_254570(pairlist, &tmp8, &tmpC);
        s32 off = 0;
        for (u32 i = 0; i < list58.count; i++) {
            char* item = (char*)(list58.data + off);
            u32 lo = *(u32*)(item + 0);
            u32 hi = *(u32*)(item + 4);
            u32 t44;
            u32 t48;
            if (lo >= hi) {
                t44 = lo;
                t48 = hi;
            } else {
                t44 = hi;
                t48 = lo;
            }
            u32 pair2[2];
            pair2[0] = t44;
            pair2[1] = t48;
            struct Res res;
            fn_1_254464(&res, pairlist, pair2);
            struct Res ra;
            struct Res rb;
            ra = res;
            rb = res;
            (void)ra;
            (void)rb;
            off += 8;
        }
        char* cursor = *(char**)(pairlist + 8);
        char fmtbuf2[512];
        while (cursor != pairlist + 4) {
            u32 keyA = *(u32*)(cursor + 0x10);
            u32 keyC = *(u32*)(cursor + 0xC);
            void* found1 = 0;
            void** p1 = *(void***)(arg0 + 0x100);
            while (p1 < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
                found1 = ((Slot15Fn*)(*(char**)*p1))[15](*p1, (void*)keyC);
                if (found1 != 0) {
                    break;
                }
                p1++;
            }
            void* found2 = 0;
            void** p2 = *(void***)(arg0 + 0x100);
            while (p2 < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
                found2 = ((Slot15Fn*)(*(char**)*p2))[15](*p2, (void*)keyA);
                if (found2 != 0) {
                    break;
                }
                p2++;
            }
            if (reported == 0) {
                fn_1_23F88C(arg1_, lbl_1_rodata_1979C);
                reported = 1;
            }
            if (found1 == 0 || found2 == 0) {
                fn_1_23F88C(arg1_, lbl_1_rodata_197BC);
            } else {
                fn_1_23939C(fmtbuf2, lbl_1_rodata_197E4,
                            *(char**)((char*)found1 + 0x14),
                            *(char**)((char*)found2 + 0x14));
                fn_1_23F88C(arg1_, fmtbuf2);
            }
            fn_1_23A7E4((void**)&cursor);
        }
        if (*(u32*)(pairlist + 4) != 0) {
            fn_1_254040(pairlist, *(void**)(pairlist + 4));
        }
        fn_1_38298(&list58, 0);
    }
    s32 result = fn_1_23FA04(arg1_) == 0;
    if (nameList.data != 0) {
        fn_1_236D24((void*)nameList.data);
    }
    return result;
}

extern "C" u32 fn_1_2530DC(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    void** p = *(void***)(arg0 + 0x100);
    u32 result = 0;
    while (p < *(void***)(arg0 + 0x100) + *(s32*)(arg0 + 0xFC)) {
        result = ((Slot14Fn*)(*(char**)*p))[14](*p, arg1);
        if (result != 0) {
            break;
        }
        p++;
    }
    return result;
}
