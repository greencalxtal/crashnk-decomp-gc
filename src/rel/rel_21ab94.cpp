// REL unit .text 0x21AB94..0x21B114: comparator on +0x34, merged
// emit over the arg0 list (and the lbl_1_bss_5E018 list when the
// +0x20 byte is set) through fn_1_21AE78 + slot +0x58, the
// fn_1_21AE78 subtree walk (slot +0x5C/+0x90, fn_800A67F4,
// fn_800AD8E4 squared-length store), and holder registration helpers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long s32;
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

extern void* lbl_1_bss_5E018;
extern void* lbl_80239590;
extern s32 lbl_8023F720;
extern void* lbl_1_bss_5D944;

extern "C" {
void* fn_1_219434();
void* fn_1_219948();
void fn_1_219B3C(void* arg);
int fn_8004E1C0();
void fn_800590E4(void* p);
void* fn_8005A8B4();
s32 fn_8007B464(void** items, s32 elemSize, void* cmp);
void fn_800A67F4(void* out, void* node20, void* in);
void fn_800A6E3C(void* out, void* src);
void fn_800AD8E4(f32* out, void* src, void* in);
void fn_80112E94(void* slot, void* obj, void* slot2);
void fn_8011318C(void* slot, void* obj, s32 idx);
void fn_801361E0(s32 saved, void* globalVal, void* handler, void** globalSlot);
void fn_1_21AB68();
s32 fn_1_21AB94(void** a, void** b);
void fn_1_21AE78(void** arg0, void** arg1);
}

extern "C" s32 fn_1_21AB94(void** arg0_, void** arg1_) {
    f32 a = *(f32*)((char*)*arg0_ + 0x34);
    f32 b = *(f32*)((char*)*arg1_ + 0x34);
    if (a == b) {
        return 0;
    }
    if (a > b) {
        return -1;
    }
    return 1;
}

static inline void emitFirstChild(void** arg1, void* item) {
    void* child = *(void**)(*(char**)((char*)item + 0x1C) + 0x10);
    ((void (**)(void**, void*))*(void**)*arg1)[0x58 / 4](arg1, child);
}

extern "C" s32 fn_1_21ABCC(void* arg0_, void** arg1) {
    char* arg0 = (char*)arg0_;
    if (*(u8*)(arg0 + 0x20) == 0) {
        List* list = *(List**)(arg0 + 0x1C);
        s32 count = list != 0 ? list->count : 0;
        void** items = list != 0 ? list->items : 0;
        for (s32 i = 0; i < count; i++) {
            fn_1_21AE78((void**)items[i], arg1);
        }
        char* list2 = *(char**)(arg0 + 0x1C);
        if (*(s32*)(list2 + 8) >= 2) {
            fn_8007B464((void**)*(void**)(list2 + 0x10), 4, (void*)fn_1_21AB94);
        }
        s32 count2 = *(s32*)(list2 + 8);
        void** items2 = *(void***)(list2 + 0x10);
        for (s32 i = 0; i < count2; i++) {
            emitFirstChild(arg1, items2[i]);
        }
        return 0;
    }
    List* listA = *(List**)(arg0 + 0x1C);
    void** itemsA = listA->items;
    s32 countA = listA != 0 ? listA->count : 0;
    for (s32 i = 0; i < countA; i++) {
        fn_1_21AE78((void**)itemsA[i], arg1);
    }
    char* listA2 = *(char**)(arg0 + 0x1C);
    if (*(s32*)(listA2 + 8) >= 2) {
        fn_8007B464((void**)*(void**)(listA2 + 0x10), 4, (void*)fn_1_21AB94);
    }
    char* globalObj = (char*)lbl_1_bss_5E018;
    List* listB = *(List**)(globalObj + 0x1C);
    void** itemsB = listB->items;
    s32 countB = listB != 0 ? listB->count : 0;
    for (s32 i = 0; i < countB; i++) {
        fn_1_21AE78((void**)itemsB[i], arg1);
    }
    char* listB2 = *(char**)(globalObj + 0x1C);
    if (*(s32*)(listB2 + 8) >= 2) {
        fn_8007B464((void**)*(void**)(listB2 + 0x10), 4, (void*)fn_1_21AB94);
    }
    void** pa = itemsA;
    void** pb = itemsB;
    void** endA = itemsA + countA;
    void** endB = itemsB + countB;
    while (pa != endA && pb != endB) {
        void* aItem = *pa;
        void* bItem = *pb;
        if (*(f32*)((char*)aItem + 0x34) < *(f32*)((char*)bItem + 0x34)) {
            emitFirstChild(arg1, aItem);
            pa++;
        } else {
            emitFirstChild(arg1, bItem);
            pb++;
        }
    }
    while (pa != endA) {
        emitFirstChild(arg1, *pa);
        pa++;
    }
    while (pb != endB) {
        emitFirstChild(arg1, *pb);
        pb++;
    }
    return 0;
}

extern "C" void fn_1_21AE78(void** arg0_, void** arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* obj34 = *(char**)(arg1 + 0x34);
    s32 idx1 = *(s32*)((char*)lbl_80239590 + 8);
    char* innerList = *(char**)(obj34 + 0x44);
    void** itemsBase = *(void***)(*(char**)(obj34 + 0x10) + 0x10);
    s32 idx2 = *(s32*)(innerList + idx1 * 4);
    char* node = (char*)itemsBase[idx2];
    s32 sel = *(s32*)(node + 0x18);
    char* var;
    if (sel >= 0) {
        var = *(char**)(*(char**)(node + 0x10) + sel * 4);
    } else if (*(s32*)(node + 8) != 0) {
        var = *(char**)(*(char**)(node + 0x10) + (*(s32*)(node + 8) - 1) * 4);
    } else {
        var = *(char**)(node + 0x14);
    }
    f32 sp14[4];
    fn_800A6E3C(sp14, var + 0xC);
    void** cur = (void**)arg0_;
    s32 count = *(s32*)(arg0 + 0x30);
    for (s32 i = 0; i < count; i++) {
        List* list = *(List**)((char*)cur + 0x1C);
        void** items = list->items;
        void** next = (void**)items[0];
        u64 ret = ((u64 (**)(void**, void*))*(void**)*arg1_)[0x5C / 4](arg1_, items);
        ((void (**)(void**, u64, u32))*(void**)*next)[0x90 / 4](next, ret, (u32)ret);
        fn_800A67F4(sp14, (char*)next + 0x20, sp14);
        cur = next;
    }
    f32 sp8[3];
    fn_800AD8E4(sp8, arg0 + 0x24, sp14);
    *(f32*)(arg0 + 0x34) = sp8[0] * sp8[0] + sp8[1] * sp8[1] + sp8[2] * sp8[2];
}

extern "C" void* fn_1_21AFC0() {
    fn_8005A8B4();
    RefObj* sp8 = (RefObj*)fn_1_219434();
    fn_80112E94(&lbl_1_bss_5E018, sp8, &lbl_1_bss_5E018);
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
    return sp8;
}

extern "C" void fn_1_21B034(void* arg0_) {
    RefObj* arg0 = (RefObj*)arg0_;
    s32 old = *(s32*)((char*)arg0 + 4);
    *(s32*)((char*)arg0 + 4) = old + 1;
    fn_8011318C(&lbl_1_bss_5E018, arg0_, old);
    arg0->refs--;
    if ((arg0->refs & 0x7FFFFF) == 0) fn_800590E4(arg0);
}

extern "C" void fn_1_21B09C() {
    fn_8004E1C0();
    lbl_1_bss_5E018 = fn_1_219948();
    s32 saved = lbl_8023F720;
    if (lbl_1_bss_5D944 == 0 || (*(u32*)((char*)lbl_1_bss_5D944 + 0x24) & 4) == 0) {
        fn_1_219B3C(lbl_1_bss_5D944);
    }
    fn_801361E0(saved, lbl_1_bss_5D944, (void*)fn_1_21AB68, &lbl_1_bss_5D944);
}
