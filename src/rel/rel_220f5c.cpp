// REL unit .text 0x220F5C..0x2210FC: fn_1_220F5C, the slot allocator of a VV
// buffer. It takes the first child of list +0x20, grows the slot array of its
// handle when the requested range does not fit (filling new slots through the
// vtable), reserves a + (b * a) units at the object's running offset +0x30 and
// returns the old offset and the reserved size through two out pointers.
#include "rel/vv_ref.h"

struct Obj220F {
    u8 pad0[0x20];
    VList* list20;  // 0x20
    u8 pad24[8];
    s32 w2c;        // 0x2C stride
    s32 w30;        // 0x30 running offset
};

extern "C" {
void* lbl_1_bss_58950[];
extern u32 lbl_1_bss_58960;
extern char lbl_80239B10[];
u8 fn_8005A5AC(void* p, void* meta);
void fn_1_1E9238(void* e, void* res, u32 cnt, u32 d, u32 f);
}

static inline u32 rd32(void* p, u32 off) { return *(u32*)((u8*)p + off); }

extern "C" void fn_1_220F5C(Obj220F* self, u32 a, u32 b, u32* outOffset, u32* outSize) {
    FRt* e0 = (FRt*)self->list20->data[0];
    FRt* e = (e0 && fn_8005A5AC(e0, lbl_1_bss_58950[0])) ? e0 : 0;
    u32 size = a * b;
    u32 need = self->w30 + size;
    FRt* obj = (FRt*)*(void**)((u8*)e + lbl_1_bss_58960 * 4 + 0x34);
    if (rd32(obj, 0xC) < need) {
        u32 have = rd32(obj, 0xC);
        u32 stride = self->w2c;
        u32 blocks = (size - 1 + stride) / stride;
        u32 target = have + stride * blocks;
        void* res = ((void* (*)(FRt*))(obj->vt[0x58 / 4]))(obj);
        fn_1_1E9238(e, res, target, 0, 0);
        for (u32 i = self->w30; i < target; i++) {
            FRt* o2 = (FRt*)*(void**)((u8*)e + lbl_1_bss_58960 * 4 + 0x34);
            ((void (*)(FRt*, u32, void*))(o2->vt[0x68 / 4]))(o2, i, lbl_80239B10);
        }
    }
    u32 base = rd32(e, 0x18);
    ((void (*)(FRt*, u32, u32, u32))(e->vt[0x90 / 4]))(e, 4, base + b, 0);
    for (u32 i = 0; i < b; i++) {
        ((void (*)(FRt*, u32, u32))(e->vt[0x94 / 4]))(e, base + i, a);
    }
    *outOffset = self->w30;
    *outSize = size;
    self->w30 = self->w30 + size;
}
