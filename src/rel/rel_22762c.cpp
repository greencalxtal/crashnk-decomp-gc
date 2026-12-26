// REL unit .text 0x22762C..0x227E44: fn_1_22762C builds a descriptor
// object configured through fn_1_1E92BC/fn_1_1E92FC with a float
// table from fn_1_2250AC, appends it to the list nested at
// arg0+0xA8->+0x20 (after draining it) when arg1 is zero;
// fn_1_227830 validates the first item of that list, then appends
// the +0xA0/+0xA4 objects to their arg1 buckets and pops them back
// with the bucket callback at +0x1C.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

struct List {
    u8 pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

struct DescLocal {
    s32 f0;         // +0x00
    s32 stride;     // +0x04
    s32 f8;         // +0x08
    s32 fC;         // +0x0C
    f32* buf;       // +0x10
    s32 bufStride;  // +0x14
    s32 f18;  // fn_800D84A4 clears 7 words
};

extern "C" {
void fn_1_22454C(void* arg0, u8 arg1);
void* fn_1_1E8B78(int v);
void fn_1_224930(void* a, void* b);
void fn_1_2250AC(f32* buf, s32 stride, f32* a, f32* b, f32 v);
void fn_1_2250EC(void* arg0, u32 validated, s32 half);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800288A4(void* vec, s32 n);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, int tag);
void fn_8005B9F8(void* list, void* item);
void fn_800AE3C0(void* out, int one, void* src);
void fn_800D84A4(void* local);
void fn_800F7BCC(void* arg1, void* list, s32 idx, void* items, void* obj);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_1_1E92BC(void* obj, DescLocal* local, s32 one, void* item, int zero, int three);
void fn_1_1E92FC(void* obj, DescLocal* local, int zero);
void fn_1_1E933C(void* obj, s32 idx);
extern s32 lbl_1_bss_58950;
extern s32 lbl_1_bss_58960;
extern float lbl_1_rodata_17998;
extern float lbl_1_rodata_1799C;
}

extern "C" void fn_1_22762C(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_22454C(arg0_, arg1);
    if (arg1 != 0) {
        return;
    }
    s32 spC = 0;
    spC = 1;
    spC = 0x10001;
    RefObj* obj = (RefObj*)fn_1_1E8B78(0);
    ((void (**)(void*, s32*, int, int, int))obj->vt)[0x74 / 4](obj, &spC, 4, 0, 0);
    ((void (**)(void*, int, int, int))obj->vt)[0x90 / 4](obj, 4, 1, 0);
    ((void (**)(void*, int, int))obj->vt)[0x94 / 4](obj, 0, 4);
    for (;;) {
        char* list = *(char**)(*(char**)(arg0 + 0xA8) + 0x20);
        s32 count = *(s32*)(list + 8);
        if (count == 0) {
            break;
        }
        RefObj* last = *(RefObj**)(*(char**)(list + 0x10) + (count - 1) * 4);
        if (last != 0) {
            last->refs--;
            if ((last->refs & 0x7FFFFF) == 0) fn_800590E4(last);
        }
        fn_800288A4(list, count - 1);
        *(void**)(*(char**)(list + 0x10) + *(s32*)(list + 8) * 4) = 0;
    }
    fn_8005B9F8(*(void**)(*(char**)(arg0 + 0xA8) + 0x20), obj);
    DescLocal local;
    fn_800D84A4(&local);
    local.stride = 3;
    local.f0 = 0;
    local.f8 = 0;
    void* item = *(void**)((char*)obj + lbl_1_bss_58960 * 4 + 0x34);
    local.fC = *(s32*)((char*)item + 0xC);
    fn_1_1E92BC(obj, &local, 1, item, 0, 3);
    f32 vecA[2];
    f32 vecB[2];
    vecA[0] = lbl_1_rodata_17998;
    vecA[1] = lbl_1_rodata_17998;
    vecB[0] = lbl_1_rodata_1799C;
    vecB[1] = lbl_1_rodata_1799C;
    fn_1_2250AC(local.buf, local.bufStride, vecB, vecA, lbl_1_rodata_17998);
    fn_1_1E92FC(obj, &local, 0);
    fn_1_1E933C(obj, -1);
    if (obj != 0) {
        obj->refs--;
        if ((obj->refs & 0x7FFFFF) == 0) fn_800590E4(obj);
    }
}

static inline void appendToBucket(void* arg1_, void* obj_) {
    char* arg1 = (char*)arg1_;
    char* obj = (char*)obj_;
    s32 idx = *(s16*)(obj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)(obj + 8) * 4);
    void* itemsBase = *(void**)(arg1 + 0x10);
    List* list = *(List**)((char*)itemsBase + idx * 4);
    s32 count = list->count;
    if (count < list->cap) {
        list->count++;
    } else {
        fn_800282F4(list, count + 1, 4);
    }
    list->items[count] = obj_;
    fn_800F7BCC(arg1_, list, idx, list->items, obj_);
}

static inline void popFromBucket(void* arg1_, void* obj_) {
    char* arg1 = (char*)arg1_;
    char* obj = (char*)obj_;
    s32 idx = *(s16*)(obj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)(obj + 8) * 4);
    void* itemsBase = *(void**)(arg1 + 0x10);
    List* list = *(List**)((char*)itemsBase + idx * 4);
    void* (*cb)(void*, void*) = *(void* (**)(void*, void*))((char*)list + 0x1C);
    if (cb != 0) {
        cb(list->items[list->count - 1], *(void**)(arg1 + 0x30));
    }
    s32 oldCount = list->count;
    list->count = oldCount - 1;
    fn_800F7BCC(arg1_, list, idx, (void*)oldCount, 0);
}

extern "C" void fn_1_227830(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* listA8 = *(char**)(arg0 + 0xA8);
    char* list20 = *(char**)(listA8 + 0x20);
    u32 validated = *(u32*)(*(char**)(list20 + 0x10));
    if (validated == 0 || fn_8005A5AC((void*)validated, lbl_1_bss_58950) == 0) {
        validated = 0;
    }
    fn_1_2250EC(arg0_, validated, *(s32*)(arg0 + 0x30) / 2);
    f32 vec[4];
    fn_800AE3C0(vec, 1, *(void**)(*(char**)(arg0 + 0x78) + 0x1C));
    vec[3] = lbl_1_rodata_17998;
    void* objA0 = *(void**)(arg0 + 0xA0);
    ((void (**)(void*, f32*))*(void**)objA0)[0x74 / 4](objA0, vec);
    appendToBucket(arg1, objA0);
    void* objA4 = *(void**)(arg0 + 0xA4);
    appendToBucket(arg1, objA4);
    fn_8012AF7C(*(void**)(*(char**)(arg0 + 0x68) + 0x44), *(void**)(arg0 + 0xA8), arg1);
    popFromBucket(arg1, objA4);
    popFromBucket(arg1, objA0);
    fn_1_224930(arg0_, arg1);
}
