// REL unit .text 0x395A0..0x39638 (Front end: menu logic, saves, network setup).
// fn_1_395A0 lazily creates the object cached in lbl_1_bss_BE8C (allocator
// at lbl_1_bss_730+0x54, vtable slot 0x1C with size 0xC, then fn_1_3A9A8)
// and copies the cached pointer into self+0x14.
//
// EQUIVALENT, not matching (equivalents log): same calls and offsets as
// build/GCNE7D/main_rel/asm/auto/tu_0395a0.s; only register allocation differs.

typedef unsigned char u8;

#define P(p, o) (*(void**)((u8*)(p) + (o)))
// vtable slot 0x1C: allocator method, this = o, size = sz.
#define VALLOC(o, sz) ((*(void* (**)(void*, int))(*(u8**)(o) + 0x1C))((o), (sz)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_BE8C;
extern "C" void* fn_1_136A10(void* a, int b);
extern "C" void* fn_1_3A9A8(void* obj, void* mgr);

extern "C" void fn_1_395A0(u8* self) {
    void* mgr = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    if (lbl_1_bss_BE8C == 0) {
        void* r = VALLOC(mgr, 0xC);
        if (r) r = fn_1_3A9A8(r, mgr);
        lbl_1_bss_BE8C = r;
    }
    P(self, 0x14) = lbl_1_bss_BE8C;
}
