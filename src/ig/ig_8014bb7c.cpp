// Engine unit .text 0x8014BB7C..0x8014BD40: instance creation of igGuiSystemModel (size 0xB8).
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}
static inline void addRefNZ(void* p) {
    if (p) ((igObject*)p)->addRef();
}
static inline void setRef(void** slot, void* value) {
    addRefNZ(value);
    releaseRef(*slot);
    *slot = value;
}

extern "C" char lbl_80220E40[], lbl_802203A0[];
extern "C" void fn_800A66FC(void* m);

extern "C" void* fn_8014BB7C() {
    igU8* o = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0xB8, 0);
    if (o) {
        __ct__8igObjectFv(o);
        FLD(void*, o, 0) = lbl_80220E40;
        FLD(void*, o, 0x8) = 0;
        FLD(void*, o, 0) = lbl_802203A0;
        fn_800A66FC(o + 0x20);
        fn_800A66FC(o + 0x60);
        FLD(void*, o, 0xA4) = 0;
        FLD(void*, o, 0xA8) = 0;
        FLD(void*, o, 0xAC) = 0;
        FLD(void*, o, 0xB0) = 0;
    }
    void* result = *(void**)(o + lbl_802329D0->_390);
    if (o) {
        FLD(void*, o, 0) = lbl_802203A0;
        if (&FLD(void*, o, 0xB0))
            releaseRef(FLD(void*, o, 0xB0));
        if (&FLD(void*, o, 0xAC))
            releaseRef(FLD(void*, o, 0xAC));
        if (&FLD(void*, o, 0xA8))
            releaseRef(FLD(void*, o, 0xA8));
        if (&FLD(void*, o, 0xA4))
            releaseRef(FLD(void*, o, 0xA4));
        if (o) {
            FLD(void*, o, 0) = lbl_80220E40;
            if (&FLD(void*, o, 0x8))
                releaseRef(FLD(void*, o, 0x8));
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
