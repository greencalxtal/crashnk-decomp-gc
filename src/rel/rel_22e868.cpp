// REL unit .text 0x22E868..0x22E8E4: if the byte at +0x10 is zero,
// return the pooled float; else if +0x12 is zero and +0x11 is set,
// call vtable slot +0x78, set +0x12 and clear +0x11; return the
// float at +0x24.

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef float f32;

extern float lbl_1_rodata_17A28;

struct RelVirt {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d04(); virtual void d08(); virtual void d0c();
    virtual void d10(); virtual void d14(); virtual void d18(); virtual void d1c();
    virtual void d20(); virtual void d24(); virtual void d28(); virtual void d2c();
    virtual void d30(); virtual void d34(); virtual void d38(); virtual void d3c();
    virtual void d40(); virtual void d44(); virtual void d48(); virtual void d4c();
    virtual void d50(); virtual void d54(); virtual void d58(); virtual void d5c();
    virtual void d60(); virtual void d64(); virtual void d68(); virtual void d6c();
    virtual void m78();
};

extern "C" f32 fn_1_22E868(void* self) {
    char* p = (char*)self;
    if (*(u8*)(p + 0x10) == 0) {
        return lbl_1_rodata_17A28;
    }
    if ((*(u8*)(p + 0x12) == 0) & *(u8*)(p + 0x11)) {
        ((RelVirt*)p)->m78();
        *(u8*)(p + 0x12) = 1;
        *(u8*)(p + 0x11) = 0;
    }
    return *(f32*)(p + 0x24);
}
