// main_rel unit .text 0x7A8E0-0x7ADD0
// fn_1_7A8E0: loads the reader named by fn_1_7ADD0 into the float tables at
// self+0x14, 0x40, 0x60 and 0xb0/0xb4, plus two ints at 0xc and 0x10.
// fn_1_7AA28: picks a table entry from the difficulty state and returns a
// clamped integer (max(min(i2, self+0x10), self+0xc)).
#include "dolphin/types.h"

typedef void (*VFnV)(void* self, void* a);

extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_8904;
extern "C" void* lbl_1_bss_1E0A4;
extern "C" f32 lbl_1_rodata_149B8;
extern "C" f32 lbl_1_rodata_149BC;
extern "C" f32 lbl_1_rodata_149C0;
extern "C" f32 lbl_1_rodata_149C4;

extern "C" char* fn_1_7ADD0(void* self);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" s32 fn_1_57474(void* o);
extern "C" s32 fn_1_57B34(void* p, s32 k);
extern "C" f32 fn_1_57EC4(void* p, s32 k);
extern "C" f32 fn_1_5754C(void* p);
extern "C" s32 fn_1_275A0(void* mgr);
extern "C" f32 fn_1_7C768(void* v);

static void vcallv(void* obj, s32 off, void* a) {
    void** vt = *(void***)obj;
    ((VFnV)vt[off / 4])(obj, a);
}

// Index into the 8-entry table at self+0x40, clamped to 0..7.
static s32 clamp07(s32 x) {
    if (x <= 0) {
        return 0;
    }
    return x >= 7 ? 7 : x;
}

extern "C" void fn_1_7A8E0(void* self_) {
    char* self = (char*)self_;
    char* name = fn_1_7ADD0(self_);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    *(s32*)(self + 0xc) = fn_1_179780(reader, 2, 0);
    *(s32*)(self + 0x10) = fn_1_179780(reader, 3, 0);
    for (s32 j = 0; j <= 10; j++) {
        *(f32*)(self + 0x14 + 4 * j) = fn_1_1798B0(reader, j + 11, 0);
    }
    for (s32 j = 0; j <= 7; j++) {
        *(f32*)(self + 0x40 + 4 * j) = fn_1_1798B0(reader, j + 0x1f, 0);
    }
    for (s32 j = 0; j <= 19; j++) {
        *(f32*)(self + 0x60 + 4 * j) = fn_1_1798B0(reader, j + 0x33, 0);
    }
    *(f32*)(self + 0xb0) = fn_1_1798B0(reader, 0x51, 0);
    *(f32*)(self + 0xb4) = fn_1_1798B0(reader, 0x52, 0);
    fn_1_179630(reader, -1);
    vcallv(*(void**)reader, 0x2c, reader);
    *(u8*)(self + 8) = 1;
}

extern "C" s32 fn_1_7AA28(void* self_, void* obj) {
    char* self = (char*)self_;
    s32 cnt = *(s32*)((char*)obj + 0xb0);
    s32 r31 = cnt <= 0 ? 0 : (cnt >= 10 ? 10 : cnt);
    char* g = (char*)lbl_1_bss_27C0;
    s32 v = *(s32*)(g + 0x54);
    s32 k = *(s32*)(g + 0x58);
    f32 f1;
    f32 f30;
    f32 f31;
    if (v == 4) {
        s32 idx = clamp07(fn_1_57B34(obj, k) - 1);
        f30 = lbl_1_rodata_149B8;
        f31 = *(f32*)(self + 0x40 + 4 * idx);
        f1 = fn_1_57EC4(obj, k);
    } else if (v == 0 && k == 5) {
        f31 = lbl_1_rodata_149B8;
        f30 = f31;
        f1 = fn_1_57EC4(obj, 0x11);
    } else {
        s32 idx;
        if (v == 3) {
            s32 r27 = fn_1_57474(obj);
            s32 n;
            if (r27 == 1) {
                n = 1;
            } else {
                n = (r27 * 8) / (fn_1_275A0(lbl_1_bss_8904) + *(s32*)(g + 0x5c));
            }
            idx = clamp07(n - 1);
        } else {
            idx = clamp07(fn_1_57474(obj) - 1);
        }
        f31 = *(f32*)(self + 0x40 + 4 * idx);
        f32 v7 = fn_1_7C768(lbl_1_bss_1E0A4);
        f32 b0 = *(f32*)(self + 0xb0);
        f32 b4 = *(f32*)(self + 0xb4);
        f30 = v7 * (b4 - b0) + b0;
        f1 = fn_1_5754C(obj);
    }
    // clamp f1 to [rodata_149C0, rodata_149BC]
    f32 lo = f1 < lbl_1_rodata_149BC ? f1 : lbl_1_rodata_149BC;
    f1 = lo > lbl_1_rodata_149C0 ? lo : lbl_1_rodata_149C0;
    s32 c10 = *(s32*)(self + 0x10);
    s32 c12 = *(s32*)(self + 0xc);
    f32 t0 = *(f32*)(self + 0x14 + 4 * r31) * f31;
    s32 i1 = (s32)(lbl_1_rodata_149C4 * f1);
    f32 t1 = *(f32*)(self + 0x60 + 4 * i1) * t0;
    s32 i2 = (s32)(f30 * t1);
    s32 r5 = i2 < c10 ? i2 : c10;
    return r5 > c12 ? r5 : c12;
}
