// main_rel unit .text 0x226C58-0x226E6C
// fn_1_X00226C8C hands each item of the list at +0x1C to the target (two ways,
// picked by the name at +0x24), then copies +0x38..+0x40 to the node and marks
// it active (the flag fn_1_226C58 clears).
#include "rel/twins.h"

typedef float f32;

struct RefC58 {
    u32 f0;    // 0x00
    u32 refs;  // 0x04
};

struct ListC58 {
    u8 pad0[8];
    s32 count;    // 0x08
    u32 fC;       // 0x0C
    void** items; // 0x10
};

struct SelfC58 {
    u8 pad0[0x1C];
    ListC58* list;  // 0x1C
    u8 pad20[4];
    void* name;     // 0x24
    u8 pad28[0x38 - 0x28];
    f32 f38, f3C, f40;
};

struct NodeC58 {
    u8 pad0[0x2C];
    u8 active;  // 0x2C
    u8 pad2D[3];
    f32 f30, f34, f38;
};

extern "C" {
extern void* lbl_802408D8;
extern void* lbl_802420A0;
extern char lbl_1_data_325A8[];
extern void fn_1_1826C0(void* a, void* b);
extern u8 fn_8005A5AC(void* obj, void* meta);
extern s32 fn_8003D81C(void* a, void* b);
extern void fn_8012DD04(void* target, void* item);
extern void fn_80112E94(void* target, void* item);
extern void fn_800590E4(void* obj);
}

static inline RefC58* castC58(void* obj, void* meta) {
    if (obj != 0 && fn_8005A5AC(obj, meta)) {
        return (RefC58*)obj;
    }
    return 0;
}

static inline void addRefC58(RefC58* r) {
    if (r != 0) {
        r->refs = r->refs + 1;
    }
}

static inline void releaseC58(RefC58* r) {
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            fn_800590E4(r);
        }
    }
}

static inline s32 countC58(ListC58* list) {
    return list != 0 ? list->count : 0;
}

extern "C" void fn_1_226C58(void* self, NodeC58* node) {
    fn_1_1826C0(self, node);
    node->active = 0;
}

extern "C" void fn_1_X00226C8C(SelfC58* self, NodeC58* node) {
    RefC58* target = castC58(node, lbl_802408D8);
    addRefC58(target);
    if (target != 0) {
        if (fn_8003D81C(self->name, lbl_1_data_325A8) == 0) {
            RefC58* other = castC58(target, lbl_802420A0);
            addRefC58(other);
            for (s32 i = 0; i < countC58(self->list); i++) {
                fn_8012DD04(other, self->list->items[i]);
            }
            releaseC58(other);
        } else {
            for (s32 i = 0; i < countC58(self->list); i++) {
                fn_80112E94(target, self->list->items[i]);
            }
        }
    }
    releaseC58(target);
    node->active = 1;
    node->f30 = self->f38;
    node->f34 = self->f3C;
    node->f38 = self->f40;
}
