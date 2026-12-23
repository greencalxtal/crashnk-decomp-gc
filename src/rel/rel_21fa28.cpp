// REL unit .text 0x21FA28..0x22031C: fn_1_21FA28 creates the nine render
// attributes of a VV effect, sets their state and rebuilds list 0x5C from the
// shared instances fn_800872DC returns for them, followed by the object 0x58.
#include "rel/vv_ref.h"
#include "rel/vv_slots.h"

struct VvVec4 {
    float x, y, z, w;
};

struct VvEffect {
    u8 pad0[0x58];
    FRt* material;  // 0x58
    VList* attrs;   // 0x5C
};

extern "C" {
void* fn_8011D09C(void* self);
void* fn_800877DC();
void* fn_8005A8B4(void* self);
void fn_800872DC(FRt** out, void* ctx, FRt** key);
void fn_8005B9F8(void* list, void* obj);
FRt* fn_80089144(void* pool);
FRt* fn_80089F80(void* pool);
FRt* fn_800924F0(void* pool);
FRt* fn_8009ACD8(void* pool);
FRt* fn_80086BA8(void* pool);
FRt* fn_80086804(void* pool);
FRt* fn_8008BA80(void* pool);
FRt* fn_8008C8E0(void* pool);
FRt* fn_8008CC54(void* pool);
}

static inline void addShared(VvEffect* self, void* ctx, const VRef& attr) {
    VRef key(attr);
    VRef shared;
    fn_800872DC(&shared.p, ctx, &key.p);
    fn_8005B9F8(self->attrs, shared.p);
}

#define ATTR(r) ((VvSlots*)r.p)

extern "C" void fn_1_21FA28(VvEffect* self) {
    fn_8011D09C(self);
    void* ctx = fn_800877DC();
    VRef a(fn_80089144(fn_8005A8B4(self)));
    VRef b(fn_80089F80(fn_8005A8B4(self)));
    VRef c(fn_800924F0(fn_8005A8B4(self)));
    VRef d(fn_8009ACD8(fn_8005A8B4(self)));
    VRef e(fn_80086BA8(fn_8005A8B4(self)));
    VRef f(fn_80086804(fn_8005A8B4(self)));
    VRef g(fn_8008BA80(fn_8005A8B4(self)));
    VRef h(fn_8008C8E0(fn_8005A8B4(self)));
    VRef i(fn_8008CC54(fn_8005A8B4(self)));
    ATTR(a)->s74(1);
    ATTR(a)->s78(1);
    ATTR(b)->s74(1);
    ATTR(c)->s74(0);
    ATTR(d)->s74(1);
    ATTR(e)->s74(1);
    ATTR(f)->s74(4);
    ATTR(g)->s78(0);
    ATTR(h)->s74(1);
    ATTR(i)->s74(0);
    VvVec4 color;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    ((VvSink*)self->material)->s74(&color);
    self->attrs->clear();
    addShared(self, ctx, a);
    addShared(self, ctx, b);
    addShared(self, ctx, c);
    addShared(self, ctx, d);
    addShared(self, ctx, e);
    addShared(self, ctx, f);
    addShared(self, ctx, g);
    addShared(self, ctx, h);
    addShared(self, ctx, i);
    fn_8005B9F8(self->attrs, self->material);
}
