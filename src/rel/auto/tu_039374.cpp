// REL unit .text 0x39374..0x393E8 (Front end: menu logic, saves, network setup).
// fn_1_39374 lazily creates the object cached in lbl_1_bss_CBF0 (allocator
// at lbl_1_bss_730+0x54, vtable slot 0x1C with size 0x10, then fn_1_3F378)
// and copies the cached pointer into self+0x18.
//
// EQUIVALENT, not matching (equivalents log): same calls and offsets as
// build/GCNE7D/main_rel/asm/auto/tu_039374.s; only register allocation differs.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;

#define P(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_CBF0;
extern "C" void* fn_1_136A10(void* a, int b);
extern "C" void* fn_1_3F378(void* obj, void* mgr);

struct AllocV {
    IG_MWCC_VT_HEADER();
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void* alloc(int size);
};

extern "C" void fn_1_39374(u8* self) {
    void* mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_CBF0 == 0) {
        void* r = ((AllocV*)mgr)->alloc(0x10);
        if (r) r = fn_1_3F378(r, mgr);
        lbl_1_bss_CBF0 = r;
    }
    P(self, 0x18) = lbl_1_bss_CBF0;
}
