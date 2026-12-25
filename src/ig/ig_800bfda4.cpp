// ig unit .text 0x800BFDA4-0x800BFE7C: fn_800BFDA4, creates a
// temporary 0x1C-byte igObject, reads one engine-configured word and destroys it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_802100A0[];
extern char lbl_802127B8[];
}

// Drops one reference (count at +4), frees the object at zero.
static void dropRef(void* p) {
    igU32* rc = (igU32*)((char*)p + 4);
    *rc -= 1;
    if ((*rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// As in retail, the field is read even when the allocation fails.
extern "C" void* fn_800BFDA4() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_802100A0;
        *(void**)(obj + 8) = 0;
        *(void**)obj = (void*)lbl_802127B8;
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj == 0)
        return result;

    *(void**)obj = (void*)lbl_802127B8;
    *(void**)obj = (void*)lbl_802100A0;
    if (*(void**)(obj + 8) != 0)
        dropRef(*(void**)(obj + 8));
    __dl__8igObjectFPv(obj);
    return result;
}
