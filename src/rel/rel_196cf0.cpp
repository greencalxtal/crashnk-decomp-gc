// REL unit .text 0x196CF0..0x196F40 (fn_1_196CF0, fn_1_196DCC):
//   fn_1_196CF0 finds an item in the container at arg0+0x14 (count at
//     +8, items array pointer at +0x10) by id arg1, either through the
//     item's vtable slot at +0x4C (arg2 != 0) or through fn_8005A5AC;
//     returns the item or NULL.
//   fn_1_196DCC removes the matching item: releases its reference,
//     removes it from the list through fn_800288A4(list, index), clears
//     the vacated tail slot items[count], and returns 1 (0 if absent).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* item, u32 id);
void fn_800288A4(void* list, s32 index);
}

struct Item {
    void** vt;
    u32 refs;  // 0x04
};

struct List {
    u8 pad0[8];
    s32 count;     // 0x08
    u8 padC[4];
    Item** items;  // 0x10
};

struct Owner {
    u8 pad0[0x14];
    List* list;  // 0x14
};

extern "C" Item* fn_1_196CF0(Owner* arg0, u32 arg1, u8 arg2) {
    if (arg2 != 0) {
        for (s32 i = 0; i < arg0->list->count; i++) {
            Item* item = arg0->list->items[i];
            u32 id = ((u32 (**)(void*))item->vt)[0x13](item);
            if (arg1 == id) {
                return item;
            }
        }
    } else {
        for (s32 i = 0; i < arg0->list->count; i++) {
            Item* item = arg0->list->items[i];
            if (fn_8005A5AC(item, arg1) != 0) {
                return item;
            }
        }
    }
    return 0;
}

extern "C" s32 fn_1_196DCC(Owner* arg0, u32 arg1, u8 arg2) {
    if (arg2 != 0) {
        for (s32 i = 0; i < arg0->list->count; i++) {
            Item* item = arg0->list->items[i];
            u32 id = ((u32 (**)(void*))item->vt)[0x13](item);
            if (arg1 == id) {
                List* l2 = arg0->list;
                Item* it = l2->items[i];
                if (it != 0) {
                    it->refs = it->refs - 1;
                    if ((it->refs & 0x7FFFFF) == 0) fn_800590E4(it);
                }
                fn_800288A4(l2, i);
                l2->items[l2->count] = 0;
                return 1;
            }
        }
    } else {
        for (s32 i = 0; i < arg0->list->count; i++) {
            if (fn_8005A5AC(arg0->list->items[i], arg1) != 0) {
                List* l2 = arg0->list;
                Item* it = l2->items[i];
                if (it != 0) {
                    it->refs = it->refs - 1;
                    if ((it->refs & 0x7FFFFF) == 0) fn_800590E4(it);
                }
                fn_800288A4(l2, i);
                l2->items[l2->count] = 0;
                return 1;
            }
        }
    }
    return 0;
}
