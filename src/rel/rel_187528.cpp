// REL unit .text 0x187528..0x1875E4: creates a 0x2C-byte object (vtable
// lbl_1_data_22E60, counted string at +0x28), reads one word at a meta-driven
// offset, releases the string and destroys the object.
#include "rel/meta_reg.h"

extern "C" {
extern u8 lbl_1_data_22E60[];

void* fn_1_187528(void) {
    u8* obj = (u8*)__nw__8igObjectFUlP12igMemoryPool(0x2c, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_22E60;
        *(void**)(obj + 0x28) = 0;
    }
    void* meta = (void*)lbl_802329D0;
    void* result = 0;
    if (obj) result = *(void**)(obj + *(u32*)((u8*)meta + 0x390));
    if (obj) {
        *(void**)obj = lbl_1_data_22E60;
        reg_release_name(*(void**)(obj + 0x28));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
}
