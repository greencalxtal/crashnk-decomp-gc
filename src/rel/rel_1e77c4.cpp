// REL unit .text 0x1E77C4..0x1E79E8.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame sync pass for one object. arg1 carries a clearable 0x200 status
// bit at +0xE4 and a system object at +0x34; arg0 has an item count at +0x50,
// a live bitset (bits at +0x5C->0x10), an item list at +0x54->0x10 and a
// parallel list at +0x58->0x10. Each marked item is inserted into a bucket
// chosen by item->0xA + sys->0x44[item->0x8], pushed with fn_800F7BCC, sent
// through arg1's vtable slot 0x58, then removed again (the bucket's optional
// +0x1C callback fires when the popped entry is this item, the +0x18 first
// index is reset to -1 when the bucket empties, and fn_800F7BCC is called a
// second time). Unmarked items are only sent through slot 0x58. The +0x9 flag
// is set for the duration, the 0x200 bit is cleared at entry and restored at
// the end, and the count is reset.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800282F4(void* b, s32 n, s32 size);
void fn_800F7BCC(void* sys, void* bucket, s32 key);
}

struct Vt {
    u8 pad00[0x58];
    void (*slot58)(void* self, void* item);  // 0x58
};

struct Base {
    Vt* vt;          // 0x00
    u8 pad04[0x30];
    void* sys34;     // 0x34
    u8 pad38[0xAC];
    u32 flagsE4;     // 0xE4
};

struct Array {
    u8 pad00[0x10];
    void** items;  // 0x10
};

struct Sys {
    u8 pad00[0x10];
    Array* arr10;   // 0x10
    u8 pad14[0x1C];
    void* arg30;    // 0x30
    u8 pad34[0x10];
    s32* keys44;    // 0x44
};

struct Item {
    u8 pad00[0x8];
    s16 idx08;  // 0x08
    s16 off0A;  // 0x0A
};

struct Bucket {
    u8 pad00[0x8];
    s32 used08;   // 0x08
    s32 cap0C;    // 0x0C
    void** items; // 0x10
    u8 pad14[0x4];
    s32 first18;  // 0x18
    void (*cb1C)(void*);  // 0x1C
};

struct Obj {
    u8 pad00[0x9];
    u8 flag09;      // 0x09
    u8 pad0A[0x46];
    s32 count50;    // 0x50
    Array* list54;  // 0x54
    Array* list58;  // 0x58
    Array* bits5C;  // 0x5C
};

extern "C" void fn_1_1E77C4(Obj* arg0, Base* arg1) {
    Sys* sys = (Sys*)arg1->sys34;
    u32 flags = arg1->flagsE4;
    arg1->flagsE4 = flags & ~0x200u;
    s32 keep = flags & 0x200u;
    arg0->flag09 = 1;
    for (s32 i = 0; i < arg0->count50; i++) {
        Item* item = (Item*)arg0->list54->items[i];
        if (((u32*)arg0->bits5C->items)[i >> 5] & (1u << (i & 0x1F))) {
            s32 key = item->off0A + sys->keys44[item->idx08];
            Bucket* b = (Bucket*)((Array*)sys->arr10)->items[key];
            if (b->first18 < 0) {
                b->first18 = b->used08;
            }
            s32 idx = b->used08;
            if (idx < b->cap0C) {
                b->used08 = idx + 1;
            } else {
                fn_800282F4(b, idx + 1, 4);
            }
            b->items[idx] = item;
            fn_800F7BCC(sys, b, key);
            arg1->vt->slot58(arg1, arg0->list58->items[i]);
            s32 key2 = item->off0A + sys->keys44[item->idx08];
            Bucket* b2 = (Bucket*)((Array*)sys->arr10)->items[key2];
            void (*cb)(void*) = b2->cb1C;
            if (cb != 0 && b2->items[b2->used08 - 1] == item) {
                cb(sys->arg30);
            }
            b2->used08 = b2->used08 - 1;
            if (b2->used08 == b2->first18) {
                b2->first18 = -1;
            }
            fn_800F7BCC(sys, b2, key2);
        } else {
            arg1->vt->slot58(arg1, arg0->list58->items[i]);
        }
    }
    arg0->flag09 = 0;
    if (keep != 0) {
        arg1->flagsE4 |= 0x200;
    }
    arg0->count50 = 0;
}
