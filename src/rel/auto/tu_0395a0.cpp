// REL unit .text 0x395A0..0x39638 (Front end: menu logic, saves, network setup).
// fn_1_395A0 lazily creates the object cached in lbl_1_bss_BE8C (allocator
// at lbl_1_bss_730+0x54, vtable slot 0x1C with size 0xC, then fn_1_3A9A8)
// and copies the cached pointer into self+0x14.
//
// Matches the retail asm (build/GCNE7D/main_rel/asm/auto/tu_0395a0.s). The
// allocator object's vtable is reached through a class with dummy virtuals so that
// mwcc loads the vptr into r12 like retail.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;

#define P(p, o) (*(void**)((u8*)(p) + (o)))

// Allocator object: vtable slot 0x1C is the 6th virtual (8 + 4 * 5).
struct Alloc395 {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03();
    virtual void d04();
    virtual void* alloc(int sz);
};

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_BE8C;
extern "C" void* fn_1_136A10(void* a, int b);
extern "C" void* fn_1_3A9A8(void* obj, void* mgr);

extern "C" void fn_1_395A0(u8* self) {
    void* mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_BE8C == 0) {
        void* r = ((Alloc395*)mgr)->alloc(0xC);
        if (r) r = fn_1_3A9A8(r, mgr);
        lbl_1_bss_BE8C = r;
    }
    P(self, 0x14) = lbl_1_bss_BE8C;
}
