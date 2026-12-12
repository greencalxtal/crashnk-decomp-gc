// REL unit .text 0x1E7FA8..0x1E8188.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// One item's per-frame send pass. When arg0->0x8 is set: fn_1_1E7A18 samples
// the current state, arg1's vtable slot 0x70 runs, fn_8012B7F0 resets the
// +0x44 handle, and fn_1_1E79E8 resolves the item. A resolved item is inserted
// into the bucket at sys->0x44[item->0x8] + item->0xA (fn_800282F4 grows it,
// fn_800F7BCC sorts it), fn_1_1E77C4 syncs the object, the item is popped
// again (bucket +0x1C callback with sys->0x30, +0x8 decrement, second
// fn_800F7BCC), fn_8012B8F8 flushes the handle, and the +0x6C view of arg1 is
// fed the +0xA0 value through fn_800286D8 before its slot 0x54 gets the
// saved +0x3C pointer and fn_1_1E9438 runs.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

extern "C" {
s32 fn_1_1E7A18(void* arg);
void* fn_1_1E79E8(void* arg0, s32 arg);
void fn_1_1E77C4(void* arg0, void* arg1);
void fn_1_1E9438();
void fn_800282F4(void* b, s32 n, s32 size);
void fn_800286D8(void* p, s32 a, s32 b, s32* v);
void fn_800F7BCC(void* sys, void* bucket, s32 key);
void fn_8012B7F0(void* h, s32 a, s32 b);
void fn_8012B8F8(void* h);
}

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
    void (*cb1C)(void*, void*);  // 0x1C
};

struct Vt1 {
    u8 pad00[0x54];
    void (*m54)(void* self, void* arg);  // 0x54
    u8 pad58[0x14];
    void* (*m6C)(void* self);            // 0x6C
    void (*m70)(void* self);             // 0x70
};

struct Arg1 {
    Vt1* vt;      // 0x00
    u8 pad04[0x30];
    Sys* sys34;   // 0x34
    u8 pad38[0x4];
    void* f3C;    // 0x3C
    u8 pad40[0x4];
    void* h44;    // 0x44
};

struct Vt2 {
    u8 pad00[0x54];
    void (*m54)(void* self, void* arg);  // 0x54
};

struct View {
    Vt2* vt;   // 0x00
    u8 pad04[0x8];
    void* p0C;  // 0x0C
};

struct Obj {
    u8 pad00[0x8];
    u8 flag08;  // 0x08
    u8 pad09[0x97];
    s32 fA0;    // 0xA0
};

extern "C" void fn_1_1E7FA8(Obj* arg0, Arg1* arg1) {
    if (arg0->flag08 == 0) {
        return;
    }
    s32 state = fn_1_1E7A18(arg0);
    void* saved = arg1->f3C;
    arg1->vt->m70(arg1);
    fn_8012B7F0(arg1->h44, 0, 0);
    Sys* sys = arg1->sys34;
    Item* item = (Item*)fn_1_1E79E8(arg0, state);
    if (item != 0) {
        s32 key = item->off0A + sys->keys44[item->idx08];
        Bucket* b = (Bucket*)((Array*)sys->arr10)->items[key];
        s32 idx = b->used08;
        if (idx < b->cap0C) {
            b->used08 = idx + 1;
        } else {
            fn_800282F4(b, idx + 1, 4);
        }
        b->items[idx] = item;
        fn_800F7BCC(sys, b, key);
    }
    fn_1_1E77C4(arg0, arg1);
    if (item != 0) {
        s32 key2 = item->off0A + sys->keys44[item->idx08];
        Bucket* b2 = (Bucket*)((Array*)sys->arr10)->items[key2];
        void (*cb)(void*, void*) = b2->cb1C;
        if (cb != 0) {
            cb(b2->items[b2->used08 - 1], sys->arg30);
        }
        b2->used08 = b2->used08 - 1;
        fn_800F7BCC(sys, b2, key2);
    }
    fn_8012B8F8(arg1->h44);
    View* v = (View*)arg1->vt->m6C(arg1);
    s32 val = arg0->fA0;
    fn_800286D8(v->p0C, 0, 1, &val);
    v->vt->m54(v, saved);
    fn_1_1E9438();
}
