// main_rel unit .text 0x7A3F4-0x7A564
// Loads the reader named by fn_1_7A7D0 and fills the five 10-float tables at
// self+0x20, 0x48, 0x70, 0x98 and 0xc0 (the first two squared), then calls the
// vtable entry at self+0xc.
#include "dolphin/types.h"

typedef void (*VFnV)(void* self, void* a);
typedef void (*FnI)(void* self, s32 a);

extern "C" void* lbl_1_bss_E78;
extern "C" f32 lbl_1_rodata_149A0;

extern "C" char* fn_1_7A7D0(void* self);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);

static void vcallv(void* obj, s32 off, void* a) {
    void** vt = *(void***)obj;
    ((VFnV)vt[off / 4])(obj, a);
}

extern "C" void fn_1_7A3F4(void* self_) {
    char* self = (char*)self_;
    char* name = fn_1_7A7D0(self_);
    void* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    *(u32*)(self + 0x18) = __cvt_fp2unsigned((double)(lbl_1_rodata_149A0 * fn_1_1798B0(reader, 2, 0)));
    *(u32*)(self + 0x1c) = __cvt_fp2unsigned((double)(lbl_1_rodata_149A0 * fn_1_1798B0(reader, 3, 0)));
    for (s32 i = 0; i < 10; i++) {
        s32 row = i + 11;
        f32 a = fn_1_1798B0(reader, row, 2);
        *(f32*)(self + 0x20 + 4 * i) = a * a;
        f32 b = fn_1_1798B0(reader, row, 4);
        *(f32*)(self + 0x48 + 4 * i) = b * b;
        *(f32*)(self + 0x70 + 4 * i) = fn_1_1798B0(reader, row, 6);
        *(f32*)(self + 0x98 + 4 * i) = fn_1_1798B0(reader, row, 8);
        *(f32*)(self + 0xc0 + 4 * i) = fn_1_1798B0(reader, row, 10);
    }
    fn_1_179630(reader, -1);
    vcallv(*(void**)reader, 0x2c, reader);
    *(u8*)(self + 0x10) = 1;
    void** tbl = *(void***)(self + 0xc);
    ((FnI)tbl[6])(self_, 0);
}
