// ig unit .text 0x800BF72C-0x800BF854: fn_800BF72C, creates a
// temporary 0xD8-byte igObject, reads one engine-configured word and destroys it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_8020FD68[];
extern char lbl_80209E34[];
extern char lbl_80209D58[];
}

// Drops one reference (count at +4), frees the object at zero.
static void dropRef(void* p) {
    igU32* rc = (igU32*)((char*)p + 4);
    *rc -= 1;
    if ((*rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// As in retail, the field is read even when the allocation fails.
extern "C" void* fn_800BF72C() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0xD8, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_8020FD68;
        *(void**)(obj + 0x44) = 0;
        *(void**)(obj + 0x58) = 0;
        *(void**)obj = (void*)lbl_80209E34;
        *(void**)obj = (void*)lbl_80209D58;
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj == 0)
        return result;

    *(void**)obj = (void*)lbl_80209D58;
    *(void**)obj = (void*)lbl_80209E34;
    *(void**)obj = (void*)lbl_8020FD68;
    char* s58 = *(char**)(obj + 0x58);
    if (s58 != 0) {
        igStringHeader* h = (igStringHeader*)(s58 - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
    if (*(void**)(obj + 0x44) != 0)
        dropRef(*(void**)(obj + 0x44));
    __dl__8igObjectFPv(obj);
    return result;
}
