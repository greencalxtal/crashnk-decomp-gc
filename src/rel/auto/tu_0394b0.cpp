// REL unit .text 0x394B0..0x39530 (Front end: menu logic, saves, network setup).
// fn_1_394B0 lazily creates the object cached in lbl_1_bss_D26C (allocator
// at lbl_1_bss_730+0x54, vtable slot 0x1C with size 0x2C, then fn_1_3FA64).
// It has no arguments: the retail code never reads r3.
//
// EQUIVALENT, not matching (equivalents log): same calls and offsets as
// build/GCNE7D/main_rel/asm/auto/tu_0394b0.s; only register allocation differs.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
// vtable slot 0x1C (8 + 4 * 5 dummies): allocator method, this = o, size = sz.
struct VAlloc {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04();
    virtual void* alloc(int sz);
};

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_D26C;
extern "C" void* fn_1_136A10(void* a, int b);
extern "C" void* fn_1_3FA64(void* obj, void* mgr);

extern "C" void fn_1_394B0(void) {
    void* mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_D26C == 0) {
        void* r = ((VAlloc*)mgr)->alloc(0x2C);
        if (r) r = fn_1_3FA64(r, mgr);
        lbl_1_bss_D26C = r;
    }
}
