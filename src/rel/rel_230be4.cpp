// main_rel unit .text 0x230BE4-0x230F80
#include "rel/vv_stencil.h"

struct SsBody {
    u8 pad0[0x1C];
    f32 f1C;  // 0x1C
    f32 f20;  // 0x20
    u8 pad24[0x34 - 0x24];
    u8 f34;   // 0x34
};

struct SsNode {
    u8 pad0[0x84];
    SsBody* f84;  // 0x84
};

struct SsList {
    u8 pad0[0x24];
    s32 count;    // 0x24
    u8** items;   // 0x28
};

struct SsTarget {
    u8 pad0[0x130];
    f32 f130;  // 0x130
};

struct SsObj {
    u8 pad0[0xC];
    SsNode* fC;      // 0x0C
    SsList* f10;     // 0x10
    void* f14;       // 0x14
    u8 pad18[8];
    SsTarget* f20;   // 0x20
};

extern "C" {
void fn_1_293F64(SsList* list, s32 mode);
void fn_1_2AA8AC(SsNode* node, const SsVec4* v);
void fn_1_2AADA4(SsNode* node, int v);
SsVec4* fn_1_2AA8D0(SsNode* node);
void fn_1_23C880(SsObj* obj, void* item);
void fn_1_23C72C(void* dst, void* item, void* a, void* b);
void fn_1_234BA8();
f32 fn_1_27B1F8(void* p);
int fn_1_231290(SsManager* self, SsObj* obj);
void* fn_1_23147C(SsManager* self, SsObj* obj, int i);
void fn_1_2921D8(void* p, void* arg);
void fn_1_2327BC(void* p, SsObj* obj);
void fn_1_2315E0(SsManager* self, SsObj* obj, void* a, void* b, void* c);
extern const f32 lbl_1_rodata_17A74;  // 0.1f
extern f32 lbl_1_bss_60E54;
}

// Adds obj to the manager: the first one becomes the host (f64), later ones
// hand their list items over to it.
extern "C" SsObj* fn_1_230BE4(SsManager* self, SsObj* obj) {
    if (self->f4 != 0) {
        fn_1_293F64(obj->f10, self->fC);
        SsBody* body = obj->fC->f84;
        body->f1C = lbl_1_rodata_17A74;
        if (body->f1C == lbl_1_bss_60E54 && body->f20 == lbl_1_bss_60E54) body->f34 = 0;
        SsVec4 v;
        v.copy(self->v10);
        fn_1_2AA8AC(obj->fC, &v);
    }
    fn_1_2AADA4(obj->fC, 1);
    obj->f20->f130 = lbl_1_rodata_17A68;
    if (self->f64 != 0) {
        u32 n = 0;
        SsList* list = obj->f10;
        u32 base = ((SsObj*)self->f64)->f10->count;
        while (list->count != 0) {
            u8* item = list->items[0];
            fn_1_23C880(obj, item);
            fn_1_23C72C(self->f64, item, item + 0x30, item + 0x40);
            n++;
        }
        SsEntry* e = self->arr.grow();
        e->obj = obj;
        e->flag = 0;
        e->f8 = base;
        e->fC = n;
    } else {
        self->f64 = obj;
        SsVec4* src = fn_1_2AA8D0(((SsObj*)self->f64)->fC);
        self->v30.set(src->x, src->y, src->z, src->w);
        self->dir.copy(self->v30);
        ssNormalise(&self->dir);
        SsEntry* e = self->arr.grow();
        e->obj = obj;
        e->flag = 0;
        e->f8 = 0;
        e->fC = ((SsObj*)self->f64)->f10->count;
        fn_1_234BA8();
        self->f50 = fn_1_27B1F8(((SsObj*)self->f64)->f14);
    }
    if (self->f20 != 0) {
        int count = fn_1_231290(self, obj);
        for (int i = 0; i < count; i++) {
            fn_1_2921D8(fn_1_23147C(self, obj, i), self->f20);
        }
    }
    fn_1_2327BC(self->f74, obj);
    if (self->f24 != 0) fn_1_2315E0(self, obj, self->f24, self->f28, self->f2C);
    return obj;
}
