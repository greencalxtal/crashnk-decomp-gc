// REL unit .text 0x220C20..0x220DC0: fn_1_220C20, the load/reset step of a VV
// effect object. With flag clear it asks a runtime object for a handle, sends it
// a descriptor and a configuration call, feeds each slot of the handle through
// the vtable, then drains the list at +0x20 and appends the handle to it.
#include "rel/vv_ref.h"

struct Obj20C {
    u8 pad0[0x20];
    VList* list20;  // 0x20
    u8 pad24[8];
    s32 w2c;        // 0x2C
    s32 w30;        // 0x30
};

extern "C" {
void fn_8011CE18(void* self, u32 flag);
void* fn_1_1E8B78(int v);
void fn_8005B9F8(void* list, void* obj);
void fn_800288A4(void* list, s32 index);
extern u32 lbl_1_bss_58960;
extern char lbl_80239B10[];
}

extern "C" void fn_1_220C20(Obj20C* self, u8 flag) {
    fn_8011CE18(self, flag);
    if (flag) return;
    self->w30 = 0;
    u32 desc = 0x00010001;  // the retail stores leave this final word
    FRt* t = (FRt*)fn_1_1E8B78(0);
    VRef tref(t);
    ((void (*)(FRt*, void*, s32, u32, u32))(t->vt[0x74 / 4]))(t, &desc, self->w2c, 0, 0);
    ((void (*)(FRt*, u32, u32, u32))(t->vt[0x90 / 4]))(t, 4, 0, 0);
    for (s32 i = self->w30; i < self->w2c; i++) {
        FRt* obj = (FRt*)*(void**)((u8*)t + lbl_1_bss_58960 * 4 + 0x34);
        ((void (*)(FRt*, s32, void*))(obj->vt[0x68 / 4]))(obj, i, lbl_80239B10);
    }
    while (self->list20->count != 0) {
        s32 n = self->list20->count;
        FRt* last = (FRt*)self->list20->data[n - 1];
        if (last) last->release();
        fn_800288A4(self->list20, n - 1);
        self->list20->data[self->list20->count] = 0;
    }
    fn_8005B9F8(self->list20, t);
}
