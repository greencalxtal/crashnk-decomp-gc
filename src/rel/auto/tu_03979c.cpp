// REL unit .text 0x3979C..0x39848 (Front end: menu logic, saves, network setup).
// fn_1_3979C clears the state words at self+0x158, +0x154 and +0xF0.
// fn_1_397B0 lazily creates the object cached in lbl_1_bss_12C5C (allocator
// at lbl_1_bss_730+0x54, vtable slot 0x1C with size 0xC0, then fn_1_4CCA8)
// and copies the cached pointer into self+0x15C.
//
// EQUIVALENT, not matching (equivalents log): same calls and offsets as
// build/GCNE7D/main_rel/asm/auto/tu_03979c.s; only register allocation differs.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;

#define S(p, o) (*(int*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
// vtable slot 0x1C: allocator method, this = o, size = sz.
#define VALLOC(o, sz) ((*(void* (**)(void*, int))(*(u8**)(o) + 0x1C))((o), (sz)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* fn_1_136A10(void* a, int b);
extern "C" void* fn_1_4CCA8(void* obj, void* mgr);

// Vtable view: 5 dummy slots, so the slot sits at vtable offset 0x1C.
struct VtView5 {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void* alloc(int sz);
};

extern "C" void fn_1_3979C(u8* self) {
    *(u8*)(self + 0x158) = 0;
    S(self, 0x154) = 0;
    S(self, 0xF0) = 0;
}

extern "C" void fn_1_397B0(u8* self) {
    void* mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_12C5C == 0) {
        void* r = ((VtView5*)mgr)->alloc(0xC0);
        if (r) r = fn_1_4CCA8(r, mgr);
        lbl_1_bss_12C5C = r;
    }
    P(self, 0x15C) = lbl_1_bss_12C5C;
}
