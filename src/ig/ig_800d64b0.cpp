// ig unit .text 0x800D64B0-0x800D663C: creation helper of the class of
// igPointSpriteExt (instance size 0x188). It returns the word at the globals'
// +0x390 offset of a temporary instance, then destroys it (destructor inlined).
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" char lbl_801F1628[], lbl_8020A2A0[], lbl_80210970[];
extern "C" void fn_800A66FC(void* matrix);

static inline void release(void* p) {
    if (p)
        ((igObject*)p)->release();
}

extern "C" void* fn_800D64B0() {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x188, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        FLD(void*, obj, 0) = lbl_801F1628;
        FLD(void*, obj, 8) = 0;
        FLD(void*, obj, 0x10) = 0;
        FLD(void*, obj, 0) = lbl_8020A2A0;
        FLD(void*, obj, 0) = lbl_80210970;
        FLD(void*, obj, 0x18) = 0;
        fn_800A66FC(obj + 0x28);
        fn_800A66FC(obj + 0x68);
        fn_800A66FC(obj + 0xA8);
        fn_800A66FC(obj + 0xE8);
        fn_800A66FC(obj + 0x128);
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        FLD(void*, obj, 0) = lbl_80210970;
        release(FLD(void*, obj, 0x18));
        FLD(void*, obj, 0) = lbl_8020A2A0;
        FLD(void*, obj, 0) = lbl_801F1628;
        release(FLD(void*, obj, 0x10));
        release(FLD(void*, obj, 8));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
