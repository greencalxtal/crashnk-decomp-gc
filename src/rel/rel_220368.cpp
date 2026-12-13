// REL unit .text 0x220368..0x220934: fn_1_220368 finds or creates an
// entry in the +0x60 list (via fn_80028654, falling back to
// fn_1_21E78C holders), fn_1_220724 appends a pair to the +0x64 list
// and builds a segment object, fn_1_22085C stamps +0x34 onto every
// +0x68 item, fn_1_220908 forwards to fn_1_21EA98.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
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

extern void* lbl_802408D8;
extern void* lbl_802422C8;
extern char lbl_1_rodata_178B0[];
extern char lbl_1_rodata_178B4[];

extern "C" {
s32 fn_80028654(void* list, s32* key, void* cmpFn, int zero);
void* fn_1_21E78C(u32 a, void* b, void* c);
void fn_80134DAC(void* arg);
void fn_801136D0(void* arg);
void* fn_80134B3C(int v);
void fn_80057B94(void* a, void* b);
void fn_8005B9F8(void* list, void* item);
u8 fn_8005A5AC(void* obj, void* tag);
void fn_800590E4(void* p);
void fn_8011302C(void** out, void* obj, int zero);
void fn_1_21EA98(void* a, void* b, void* c);
void* fn_1_21C1FC(int zero, void* a, void* b, void* entry, f32 f1v, f32 f2v);
void fn_1_21E5C0(void* obj, f32* matrix);
void fn_1_22033C();
void fn_800282F4(void* vec, s32 n, s32 elem);
}

extern "C" s32 fn_1_220368(void* arg0_, s32 arg1, u32 arg2) {
    char* arg0 = (char*)arg0_;
    s32 sp8 = arg1;
    s32 found = fn_80028654(*(void**)(arg0 + 0x60), &sp8, (void*)fn_1_22033C, 0);
    if (found != -1) {
        return found;
    }
    if (arg2 == 0) {
        return -1;
    }
    if (lbl_802422C8 == 0 || (*(u32*)((char*)lbl_802422C8 + 0x24) & 4) == 0) {
        fn_80134DAC(lbl_802422C8);
    }
    RefObj* sp14 = (RefObj*)fn_1_21E78C(arg2, (void*)arg1, lbl_802422C8);
    if (sp14 != 0) {
        sp14->refs++;
    }
    RefObj* validated = sp14;
    if (validated == 0 || fn_8005A5AC(validated, lbl_802422C8) == 0) {
        validated = 0;
    }
    RefObj* sp10 = validated;
    if (sp10 != 0) {
        sp10->refs++;
    }
    if (sp10 != 0) {
        fn_8005B9F8(*(void**)(arg0 + 0x60), sp10);
        ((void (**)(void*, int, int))sp10->vt)[0x64 / 4](sp10, 0x40, 1);
        s32 idx = *(s32*)(*(char**)(arg0 + 0x60) + 8) - 1;
        if (sp10 != 0) {
            sp10->refs--;
            if ((sp10->refs & 0x7FFFFF) == 0) fn_800590E4(sp10);
        }
        if (sp14 != 0) {
            sp14->refs--;
            if ((sp14->refs & 0x7FFFFF) == 0) fn_800590E4(sp14);
        }
        return idx;
    }
    if (lbl_802408D8 == 0 || (*(u32*)((char*)lbl_802408D8 + 0x24) & 4) == 0) {
        fn_801136D0(lbl_802408D8);
    }
    RefObj* holder2 = (RefObj*)fn_1_21E78C(arg2, (void*)arg1, lbl_802408D8);
    if (holder2 != 0) {
        holder2->refs++;
    }
    if (sp14 != 0) {
        sp14->refs--;
        if ((sp14->refs & 0x7FFFFF) == 0) fn_800590E4(sp14);
    }
    sp14 = holder2;
    if (holder2 != 0) {
        if (sp10 != 0) {
            sp10->refs--;
            if ((sp10->refs & 0x7FFFFF) == 0) fn_800590E4(sp10);
        }
        sp10 = (RefObj*)fn_80134B3C(0);
        fn_80057B94(sp10, *(void**)((char*)sp14 + 8));
        ((void (**)(void*, void*))sp14->vt)[0x74 / 4](sp14, sp10);
        for (;;) {
            char* list = *(char**)((char*)sp10 + 0x1C);
            s32 count = list != 0 ? *(s32*)(list + 8) : 0;
            if (count == 0) {
                break;
            }
            RefObj* spC = 0;
            fn_8011302C((void**)&spC, sp10, 0);
            if (spC != 0) {
                spC->refs--;
                if ((spC->refs & 0x7FFFFF) == 0) fn_800590E4(spC);
            }
        }
        fn_8005B9F8(*(void**)(arg0 + 0x60), sp10);
        ((void (**)(void*, int, int))sp10->vt)[0x64 / 4](sp10, 0x40, 1);
        s32 idx = *(s32*)(*(char**)(arg0 + 0x60) + 8) - 1;
        if (sp10 != 0) {
            sp10->refs--;
            if ((sp10->refs & 0x7FFFFF) == 0) fn_800590E4(sp10);
        }
        if (sp14 != 0) {
            sp14->refs--;
            if ((sp14->refs & 0x7FFFFF) == 0) fn_800590E4(sp14);
        }
        return idx;
    }
    if (sp10 != 0) {
        sp10->refs--;
        if ((sp10->refs & 0x7FFFFF) == 0) fn_800590E4(sp10);
    }
    if (sp14 != 0) {
        sp14->refs--;
        if ((sp14->refs & 0x7FFFFF) == 0) fn_800590E4(sp14);
    }
    return -1;
}

extern "C" void fn_1_220724(void* arg0_, s32 arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    List* list = *(List**)(arg0 + 0x64);
    s32 count = list->count;
    if (count < list->cap) {
        list->count++;
    } else {
        fn_800282F4(list, count + 1, 8);
    }
    s32* entry = (s32*)((char*)list->items + count * 8);
    entry[0] = arg1;
    entry[1] = arg2;
    struct BigLocal {
        f32 matrix[8];
        s32 count20;
        void* self24;
        f32 f28;
        f32 f2C;
        f32 f30;
        u32 f34;
        u32 f38;
    };
    BigLocal big;
    big.matrix[0] = 0.0f;
    big.matrix[1] = 0.0f;
    big.matrix[2] = 0.0f;
    big.matrix[3] = 1.0f;
    big.matrix[4] = 1.0f;
    big.matrix[5] = 0.0f;
    big.matrix[6] = 0.0f;
    big.matrix[7] = 1.0f;
    big.count20 = 1;
    big.self24 = arg0_;
    big.f28 = *(f32*)(arg0 + 0x40);
    big.f2C = *(f32*)(arg0 + 0x44);
    big.f30 = *(f32*)(arg0 + 0x48);
    big.f34 = *(u32*)(arg0 + 0x38);
    big.f38 = *(u32*)(arg0 + 0x3C);
    RefObj* obj = (RefObj*)fn_1_21C1FC(0, (void*)lbl_1_rodata_178B4, (void*)lbl_1_rodata_178B0, entry, *(f32*)lbl_1_rodata_178B0, *(f32*)(arg0 + 0x40));
    fn_1_21E5C0(obj, big.matrix);
    *(f32*)((char*)obj + 8) = *(f32*)(arg0 + 0x34);
    fn_8005B9F8(*(void**)(arg0 + 0x68), obj);
    if (obj != 0) {
        obj->refs--;
        if ((obj->refs & 0x7FFFFF) == 0) fn_800590E4(obj);
    }
}

extern "C" void fn_1_22085C(void* arg0_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    *(f32*)(arg0 + 0x34) = farg0;
    List* list = *(List**)(arg0 + 0x68);
    s32 count = list->count;
    for (s32 i = 0; i < count; i++) {
        RefObj* item = (RefObj*)list->items[i];
        RefObj* copy = item;
        if (copy != 0) {
            copy->refs++;
        }
        *(f32*)((char*)item + 8) = farg0;
        if (copy != 0) {
            copy->refs--;
            if ((copy->refs & 0x7FFFFF) == 0) fn_800590E4(copy);
        }
    }
}

extern "C" void fn_1_220908(void* arg0, s32 arg1) {
    fn_1_21EA98((void*)arg1, *(void**)((char*)arg0 + 0x58), arg0);
}
