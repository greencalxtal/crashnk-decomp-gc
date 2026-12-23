// VV text widget: entry list release, per-entry colour refresh and transform update.
#include "global.h"

struct Ref {
    u32 vtbl;
    u32 refCount;
};

struct Vec4 {
    f32 x, y, z, w;
};

// Virtual slots by retail vtable offset.
struct Source {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual const Vec4* color(void* node); // 0x50
};

struct DrawNode {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void update(); // 0x54
    u8 _4[0x14];
    Vec4 color;
};

struct Entry {
    u8 _0[8];
    DrawNode* node;
    Source* source;
};

struct EntryList {
    u8 _0[8];
    s32 count;
    u8 _c[4];
    Entry** data;
};

struct Msg {
    u32 type;
    u32 arg;
    u32 id;
    u32 _c[3];
};

struct Widget {
    u8 _0[8];
    u8* node;
    void* list;
    u8 _10[0x18];
    EntryList* entries;
};

extern "C" void fn_8011302C(Ref** out, void* list, s32 index);
extern "C" void fn_800590E4(void* obj);
extern "C" void fn_8014F1B4(void* node, Msg* msg);
extern "C" void fn_80144BA8(Entry* entry, void* transform);
extern "C" Vec4 lbl_80239B10;
extern "C" u32 lbl_80242728;

extern "C" void fn_1_1E3FAC(Widget* self) {
    for (s32 i = self->entries->count - 1; i >= 0; i--) {
        Ref* item;
        fn_8011302C(&item, self->list, i);
        if (item != 0) {
            item->refCount--;
            if ((item->refCount & 0x7FFFFF) == 0) {
                fn_800590E4(item);
            }
        }
    }

    f32* pos = (f32*)(self->node + 0x10);
    pos[0] = lbl_80239B10.x;
    pos[1] = lbl_80239B10.y;
    pos[2] = lbl_80239B10.z;

    Msg msg;
    msg.type = 2;
    msg.arg = 0;
    msg.id = lbl_80242728;
    fn_8014F1B4(self->node, &msg);
}

extern "C" void fn_1_1E4080(Widget* self) {
    Entry* entry;
    for (s32 i = 0; i < self->entries->count; i++) {
        entry = self->entries->data[i];
        const Vec4* color = entry->source->color(self->node);
        DrawNode* node = entry->node;
        node->color.x = color->x;
        node->color.y = color->y;
        node->color.z = color->z;
        node->color.w = color->w;
        node->update();
    }
}

extern "C" void fn_1_1E412C(Widget* self) {
    for (s32 i = 0; i < self->entries->count; i++) {
        fn_80144BA8(self->entries->data[i], self->node + 0x10);
    }
}
