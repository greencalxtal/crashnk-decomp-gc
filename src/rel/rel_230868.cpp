// main_rel unit .text 0x230868-0x230B7C
#include "rel/vv_stencil.h"

struct SsHeap {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
};

extern "C" {
void* fn_1_2322C0();
void fn_1_232304(void* p);
void fn_1_230F80(SsManager* self, void* obj);
int fn_1_2361F0();
void* fn_1_235F58(void* heap);
void fn_1_236124();
void fn_80006E00(void* p);
extern const f32 lbl_1_rodata_17A54;  // -9.81f
extern const f32 lbl_1_rodata_17A6C;  // 60.0f
extern const f32 lbl_1_rodata_17A70;  // 1/30
extern void* lbl_1_bss_60E6C;
extern void* lbl_1_bss_60EF8;
extern void* lbl_1_bss_60EFC;
}

extern "C" SsManager* fn_1_230868(SsManager* self, void* owner, f32 w) {
    self->f0 = owner;
    self->arr.data = 0;
    self->arr.size = 0;
    self->arr.cap = 0x80000000;
    self->f4 = 1;
    self->f8 = 1;
    self->fC = 0;
    self->v10.set(lbl_1_rodata_17A50, lbl_1_rodata_17A50, lbl_1_rodata_17A54, w);
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f2C = 0;
    self->v30.copy(self->v10);
    self->dir.copy(self->v30);
    ssNormalise(&self->dir);
    self->f50 = lbl_1_rodata_17A50;
    self->f54 = lbl_1_rodata_17A50;
    self->f64 = 0;
    self->f58 = lbl_1_rodata_17A6C;
    self->f5C = lbl_1_rodata_17A70;
    self->f60 = 2;
    self->f74 = fn_1_2322C0();
    return self;
}

extern "C" SsManager* fn_1_230A30(SsManager* self, short flag) {
    if (self) {
        while (self->arr.size != 0) {
            fn_1_230F80(self, self->arr.data[0].obj);
        }
        self->arr.release();
        self->arr.data = 0;
        self->arr.size = 0;
        self->arr.cap = 0x80000000;
        fn_1_232304(self->f74);
        self->f74 = 0;
        fn_1_2361F0();
        lbl_1_bss_60EF8 = 0;
        lbl_1_bss_60EFC = 0;
        void* mem = lbl_1_bss_60E6C;
        ((SsHeap*)mem)->v14();
        lbl_1_bss_60E6C = 0;
        if (&self->arr) self->arr.release();
        if (flag > 0) fn_80006E00(self);
    }
    return self;
}

// fn_1_235F58 takes its argument in r3, which retail passes straight through.
extern "C" void fn_1_230B40(void* heap) {
    void* mem = fn_1_235F58(heap);
    lbl_1_bss_60E6C = mem;
    lbl_1_bss_60EF8 = mem;
    lbl_1_bss_60EFC = mem;
    fn_1_236124();
}
