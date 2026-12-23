// REL unit .text 0x187EBC..0x187F78: creates a 0x44-byte object (vtable
// lbl_1_data_22CB4, reference-counted holder at +0x40), reads one word at a
// meta-driven offset, releases the holder and destroys the object.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_22CB4[];

void* fn_1_187EBC(void) {
    u8* obj = (u8*)__nw__8igObjectFUlP12igMemoryPool(0x44, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_22CB4;
        *(void**)(obj + 0x40) = 0;
    }
    void* meta = (void*)lbl_802329D0;
    void* result = 0;
    if (obj) result = *(void**)(obj + *(u32*)((u8*)meta + 0x390));
    if (obj) {
        *(void**)obj = lbl_1_data_22CB4;
        Rt* h = *(Rt**)(obj + 0x40);
        if (h) {
            h->rc = h->rc - 1;
            if ((h->rc & 0x7FFFFF) == 0) fn_800590E4(h);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
}
