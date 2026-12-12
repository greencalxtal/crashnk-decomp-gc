// REL unit .text 0x22D2FC..0x22D4CC.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Syncs the reference-counted objects of arg0's +0x20 array against a linked
// list (lbl_1_bss_60990->0x18->0x4). Each list item is tested by fn_1_13AD88
// against the camera position in lbl_1_bss_49DB8; when it passes and its
// +0x40 id is not yet in the local id array, the object at the id's slot in
// lbl_1_bss_60990->0x10 is ref-counted in, the old +0x10 reference of the
// array object is released (fn_800590E4 at zero), the new one stored, and
// vtable slot 0x74 is called with 1. The remaining array entries get slot
// 0x74 with 0 and their reference is released and cleared.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
u8 fn_1_13AD88(void* item, void* pos);
void fn_800590E4();
}

struct Ref {
    u8 pad00[0x4];
    s32 count;  // 0x04
};

struct ItemVt {
    u8 pad00[0x74];
    void (*m74)(void* self, s32 flag);  // 0x74
};

struct Item {
    ItemVt* vt;     // 0x00
    u8 pad04[0xC];
    Ref* ref10;     // 0x10
    u8 pad14[0x2C];
    s32 id40;       // 0x40
};

struct Array {
    u8 pad00[0x10];
    void** items;  // 0x10
};

struct Node {
    void* item;   // 0x00
    Node* next;   // 0x04
};

struct ListHead {
    u8 pad00[0x4];
    Node* first04;  // 0x04
};

struct Global {
    u8 pad00[0x10];
    Array* arr10;     // 0x10
    u8 pad14[0x4];
    ListHead* list18; // 0x18
};

struct Obj {
    u8 pad00[0x20];
    Array* arr20;  // 0x20
    s32 count24;   // 0x24
};

extern "C" Global* lbl_1_bss_60990;
extern "C" float lbl_1_bss_49DB8[4];

extern "C" void fn_1_22D2FC(Obj* arg0) {
    Global* g = lbl_1_bss_60990;
    float* cam = lbl_1_bss_49DB8;
    s32 ids[16];
    s32 count = 0;
    for (Node* n = g->list18->first04; n != 0 && count < arg0->count24;
         n = n->next) {
        Item* item = (Item*)n->item;
        float pos[3];
        pos[0] = cam[0];
        pos[1] = cam[1];
        pos[2] = cam[2];
        if (fn_1_13AD88(item, pos) != 0) {
            s32 id = item->id40;
            s32 i = 0;
            while (i < count && ids[i] != id) {
                i++;
            }
            if (i == count) {
                Ref* ref = (Ref*)((Array*)g->arr10)->items[id];
                Item* obj = (Item*)((Array*)arg0->arr20)->items[count];
                if (ref != 0) {
                    ref->count = ref->count + 1;
                }
                Ref* old = obj->ref10;
                if (old != 0) {
                    old->count = old->count - 1;
                    if ((old->count & 0x7FFFFF) == 0) {
                        fn_800590E4();
                    }
                }
                obj->ref10 = ref;
                obj->vt->m74(obj, 1);
                ids[count] = id;
                count++;
            }
        }
    }
    for (s32 i = count; i < arg0->count24; i++) {
        Item* obj = (Item*)((Array*)arg0->arr20)->items[i];
        obj->vt->m74(obj, 0);
        obj = (Item*)((Array*)arg0->arr20)->items[i];
        Ref* old = obj->ref10;
        if (old != 0) {
            old->count = old->count - 1;
            if ((old->count & 0x7FFFFF) == 0) {
                fn_800590E4();
            }
        }
        obj->ref10 = 0;
    }
}
