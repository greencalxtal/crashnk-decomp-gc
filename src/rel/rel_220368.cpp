// REL unit .text 0x220368..0x220724: fn_1_220368 returns the index of the
// entry with the given key in list 0x60, creating it from obj when missing:
// either obj's entry is already of class lbl_802422C8, or a node is built to
// hold the children of an lbl_802408D8 one. Returns -1 when obj has neither.
#include "rel/vv_ref.h"
#include "rel/vv_slots.h"

struct VvOwner {
    u8 pad0[0x60];
    VList* list;  // 0x60
};

struct VvClass {
    u8 pad0[0x24];
    u32 state;  // 0x24
};

struct VvSource {
    u8 pad0[8];
    const char* name;  // 0x08
};

struct VvGroup {
    u8 pad0[0x1C];
    VList* kids;  // 0x1C
};

extern "C" {
extern VvClass* lbl_802422C8;
extern VvClass* lbl_802408D8;
s32 fn_80028654(VList* list, void* key, void* compare, s32 start);
void fn_1_22033C();
void fn_80134DAC();
void fn_801136D0();
FRt* fn_1_21E78C(void* obj, void* key, VvClass* meta);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* obj);
FRt* fn_80134B3C(void* pool);
void fn_80057B94(void* obj, const char* name);
void fn_8011302C(FRt** out, void* group, s32 index);
}

static inline void* castTo(void* obj, void* const& meta) {
    if (obj && fn_8005A5AC(obj, meta)) return obj;
    return 0;
}

static inline void hold(FRt* p) {
    if (p) p->addRef();
}

extern "C" s32 fn_1_220368(VvOwner* self, void* key, void* obj) {
    void* k = key;
    s32 found = fn_80028654(self->list, &k, (void*)fn_1_22033C, 0);
    if (found != -1) return found;
    if (obj == 0) return -1;

    if (lbl_802422C8 == 0 || !(lbl_802422C8->state & 4)) fn_80134DAC();
    VRef entry(fn_1_21E78C(obj, key, lbl_802422C8));
    hold(entry.p);
    VRef node((FRt*)castTo(entry.p, *(void* const*)&lbl_802422C8));
    hold(node.p);
    if (node.p) {
        fn_8005B9F8(self->list, node.p);
        ((VvSlots*)node.p)->s64(0x40, 1);
        return self->list->count - 1;
    }

    if (lbl_802408D8 == 0 || !(lbl_802408D8->state & 4)) fn_801136D0();
    FRt* group = fn_1_21E78C(obj, key, lbl_802408D8);
    hold(group);
    if (entry.p) entry.p->release();
    entry.p = group;
    if (group == 0) return -1;

    if (node.p) node.p->release();
    node.p = fn_80134B3C(0);
    fn_80057B94(node.p, ((VvSource*)entry.p)->name);
    ((VvSink*)entry.p)->s74(node.p);
    VvGroup* g = (VvGroup*)node.p;
    while ((g->kids ? g->kids->count : 0) != 0) {
        VRef child;
        fn_8011302C(&child.p, g, 0);
    }
    fn_8005B9F8(self->list, g);
    ((VvSlots*)node.p)->s64(0x40, 1);
    return self->list->count - 1;
}
