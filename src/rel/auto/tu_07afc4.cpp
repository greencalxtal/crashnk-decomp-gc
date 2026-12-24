// main_rel unit .text 0x7AFC4-0x7B21C
// fn_1_7AFC4: copies self+0x18 to self+0x14, and when self+0x10 is set, picks
// two table entries (indexed by a scaled value) into self+0x2c / self+0x30.
// fn_1_7B070: reads a reader's per-row table into two float arrays, scaled
// by a rodata constant, and calls the vtable entry at self+0xc.
#include "dolphin/types.h"

typedef void* (*VFn3)(void* self, s32 a, s32 b);
typedef void (*VFnV)(void* self, void* a);
typedef void (*FnI)(void* self, s32 a);

extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_E78;
extern "C" f32 lbl_1_rodata_149D0;

extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" char* fn_1_7B2F4(void* self);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);
extern "C" f32 fn_1_80264(void* a, void* b, void* c);

// Calls obj's vtable slot at byte offset off with (a, b).
static void* vcall3(void* obj, s32 off, s32 a, s32 b) {
    void** vt = *(void***)obj;
    return ((VFn3)vt[off / 4])(obj, a, b);
}

static void vcallv(void* obj, s32 off, void* a) {
    void** vt = *(void***)obj;
    ((VFnV)vt[off / 4])(obj, a);
}

extern "C" void fn_1_7AFC4(void* self_) {
    char* self = (char*)self_;
    *(s32*)(self + 0x14) = *(s32*)(self + 0x18);
    if (*(u8*)(self + 0x10) == 0) {
        return;
    }
    char* obj = (char*)lbl_1_bss_27C0;
    f32 t = fn_1_80264(lbl_1_bss_1ED2C, *(void**)(obj + 0x54), *(void**)(obj + 0x58));
    f32 nf = (f32)*(u32*)(self + 0x20);
    s32 idx = (s32)(t * nf);
    *(f32*)(self + 0x2c) = ((f32*)*(char**)(self + 0x24))[idx];
    *(f32*)(self + 0x30) = ((f32*)*(char**)(self + 0x28))[idx];
}

extern "C" void fn_1_7B070(void* self_) {
    char* self = (char*)self_;
    char* name = fn_1_7B2F4(self_);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    *(u32*)(self + 0x18) = __cvt_fp2unsigned((double)(lbl_1_rodata_149D0 * fn_1_1798B0(reader, 2, 0)));
    *(s32*)(self + 0x1c) = fn_1_179780(reader, 7, 0);
    *(s32*)(self + 0x20) = fn_1_179780(reader, 8, 0);
    *(void**)(self + 0x24) = vcall3(*(void**)self, 0x20, *(s32*)(self + 0x20) * 4, 4);
    *(void**)(self + 0x28) = vcall3(*(void**)self, 0x20, *(s32*)(self + 0x20) * 4, 4);
    f32 k = lbl_1_rodata_149D0;
    for (s32 i = 0; i < *(s32*)(self + 0x20); i++) {
        s32 row = i + 11;
        ((f32*)*(char**)(self + 0x24))[i] = fn_1_1798B0(reader, row, 0);
        ((f32*)*(char**)(self + 0x28))[i] = fn_1_1798B0(reader, row, 1);
        ((f32*)*(char**)(self + 0x28))[i] = ((f32*)*(char**)(self + 0x28))[i] * k;
        ((f32*)*(char**)(self + 0x24))[i] = ((f32*)*(char**)(self + 0x24))[i] * k;
    }
    fn_1_179630(reader, -1);
    vcallv(*(void**)reader, 0x2c, reader);
    *(u8*)(self + 0x10) = 1;
    void** tbl = *(void***)(self + 0xc);
    ((FnI)tbl[6])(self_, 0);
}
