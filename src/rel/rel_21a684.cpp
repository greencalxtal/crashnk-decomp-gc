// REL unit .text 0x21A684..0x21B16C: fn_1_21A684 swaps the globals at
// lbl_1_bss_5DCD4/5DCD8 with arg0's +0x24/+0x20, rewrites the flag
// word at arg1+0x44->+0xC and calls fn_801362B8(arg1, arg0);
// fn_1_21A75C/fn_1_21A910 register the "_cachedPackage" and scale
// handlers; fn_1_21A8AC stores five floats; fn_1_21A8D8 forwards to
// slot +0x90; fn_1_21A9CC lazily recomputes via fn_800A7A00, appends
// arg0's +0x34 object to its arg1 bucket and pops it back.

typedef unsigned char u8;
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
    unsigned char pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

extern f32 lbl_1_bss_5DCD4;
extern s32 lbl_1_bss_5DCD8;
extern char lbl_1_bss_5DCE8[];
extern char lbl_1_bss_5D960[];
extern s32 lbl_8023F720;
extern void* lbl_802408A8;
extern void* lbl_1_bss_5D8F8;
extern void* lbl_1_bss_5D90C;
extern s32 lbl_80233850;
extern char lbl_1_data_311E0[];
extern char lbl_1_rodata_17848[];

extern "C" {
s32 fn_801362B8(void* arg1, void* arg0);
int fn_8004E1C0();
void* fn_8012C44C();
u32 fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* obj, int tag);
void fn_80112030(void* arg);
void fn_1_2188E8(void* arg);
void fn_1_218DF4(void* arg);
void fn_801361E0(int saved, void* globalVal, void* handler, void** globalSlot);
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800A7A00(void* dst, void* src, f32 a, f32 b, f32 c, s32 d, s32 e);
void fn_800F7BCC(void* arg1, void* list, s32 idx, void* items, void* obj);
void fn_1_21A658(s32 arg0, void** arg1);
void fn_1_21A8D8(s32 arg0, void** arg1);
}

extern "C" void fn_1_21A684(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* flagsObj = *(char**)(arg1 + 0x44);
    s32 savedFlags = *(s32*)(flagsObj + 0xC);
    f32 savedFloat = lbl_1_bss_5DCD4;
    s32 savedInt = lbl_1_bss_5DCD8;
    lbl_1_bss_5DCD4 = *(f32*)(arg0 + 0x24);
    lbl_1_bss_5DCD8 = *(s32*)(arg0 + 0x20);
    *(u32*)(flagsObj + 0xC) = *(u32*)(flagsObj + 0xC) & ~savedFlags;
    *(u32*)(flagsObj + 0xC) |= *(u32*)(arg0 + 0x28);
    fn_801362B8(arg1_, arg0_);
    lbl_1_bss_5DCD4 = savedFloat;
    lbl_1_bss_5DCD8 = savedInt;
    *(u32*)((char*)*(void**)(arg1 + 0x44) + 0xC) &= ~*(u32*)(arg0 + 0x28);
    *(u32*)((char*)*(void**)(arg1 + 0x44) + 0xC) |= savedFlags;
}

extern "C" void fn_1_21A75C() {
    char* base = lbl_1_bss_5D960;
    *(u32*)(base + 0x378) = 1;
    *(f32*)(base + 0x374) = *(f32*)lbl_1_rodata_17848;
    fn_8004E1C0();
    RefObj* sp8 = (RefObj*)fn_8012C44C();
    ((void (**)(void*))sp8->vt)[0x4C / 4](sp8);
    u32 hash = fn_80056688(sp8, lbl_1_data_311E0);
    u32 validated = hash;
    if (validated == 0 || fn_8005A5AC((void*)validated, lbl_80233850) == 0) {
        validated = 0;
    }
    *(u32*)(base + 0x37C) = validated;
    if (lbl_802408A8 == 0 || (*(u32*)((char*)lbl_802408A8 + 0x24) & 4) == 0) {
        fn_80112030(lbl_802408A8);
    }
    s32 saved = lbl_8023F720;
    *(s32*)(base + 0x370) = *(s32*)(*(char**)((char*)saved + 0x10) + *(s32*)((char*)lbl_802408A8 + 8) * 4);
    if (lbl_1_bss_5D8F8 == 0 || (*(u32*)((char*)lbl_1_bss_5D8F8 + 0x24) & 4) == 0) {
        fn_1_2188E8(lbl_1_bss_5D8F8);
    }
    fn_801361E0(saved, lbl_1_bss_5D8F8, (void*)fn_1_21A658, &lbl_1_bss_5D8F8);
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
}

extern "C" void fn_1_21A8AC(f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    char* base = lbl_1_bss_5DCE8;
    *(f32*)(base + 0x310) = f0;
    *(f32*)(base + 0x314) = f1;
    *(f32*)(base + 0x318) = f2;
    *(f32*)(base + 0x31C) = f3;
    *(f32*)(base + 0x320) = f4;
    (*(s32*)(base + 0x324))++;
}

extern "C" void fn_1_21A8D8(s32 arg0, void** arg1) {
    ((void (**)(void**, s32))*(void**)*arg1)[0x90 / 4](arg1, arg0);
}

extern "C" void fn_1_21A910() {
    char* base = lbl_1_bss_5DCE8;
    *(s32*)(base + 0x324) = 0;
    *(f32*)(base + 0x310) = 45.0f;
    s32 saved = lbl_8023F720;
    *(f32*)(base + 0x314) = -1.0f;
    *(f32*)(base + 0x318) = 1.3333334f;
    *(f32*)(base + 0x31C) = 0.1f;
    *(f32*)(base + 0x320) = 1000.0f;
    *(s32*)(base + 0x324) = 1;
    if (lbl_1_bss_5D90C == 0 || (*(u32*)((char*)lbl_1_bss_5D90C + 0x24) & 4) == 0) {
        fn_1_218DF4(lbl_1_bss_5D90C);
    }
    fn_801361E0(saved, lbl_1_bss_5D90C, (void*)fn_1_21A8D8, &lbl_1_bss_5D90C);
}

static inline s32 bucketIndex(char* arg1, char* obj) {
    return *(s16*)(obj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)(obj + 8) * 4);
}

extern "C" s32 fn_1_21A9CC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (*(s32*)(arg0 + 0x30) < *(s32*)(lbl_1_bss_5DCE8 + 0x324)) {
        char* obj34 = *(char**)(arg0 + 0x34);
        fn_800A7A00(obj34 + 0xC, obj34,
            0.017453292f * *(f32*)(lbl_1_bss_5DCE8 + 0x310),
            0.017453292f * *(f32*)(lbl_1_bss_5DCE8 + 0x314),
            *(f32*)(lbl_1_bss_5DCE8 + 0x318),
            *(s32*)(arg0 + 0x28), *(s32*)(arg0 + 0x2C));
        *(s32*)(arg0 + 0x30) = *(s32*)(lbl_1_bss_5DCE8 + 0x324);
    }
    char* obj34 = *(char**)(arg0 + 0x34);
    s32 idx = bucketIndex(arg1, obj34);
    List* list = *(List**)(*(char**)(arg1 + 0x10) + idx * 4);
    s32 count = list->count;
    if (count < list->cap) {
        list->count++;
    } else {
        fn_800282F4(list, count + 1, 4);
    }
    list->items[count] = obj34;
    fn_800F7BCC(arg1_, list, idx, list->items, obj34);
    s32 result = fn_801362B8(arg1_, arg0_);
    s32 idx2 = bucketIndex(arg1, obj34);
    List* list2 = *(List**)(*(char**)(arg1 + 0x10) + idx2 * 4);
    void* (*cb)(void*, void*) = *(void* (**)(void*, void*))((char*)list2 + 0x1C);
    if (cb != 0) {
        cb(list2->items[list2->count - 1], *(void**)(arg1 + 0x30));
    }
    s32 oldCount = list2->count;
    list2->count = oldCount - 1;
    fn_800F7BCC(arg1_, list2, idx2, (void*)oldCount, 0);
    return result;
}
