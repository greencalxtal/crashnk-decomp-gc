// Engine unit .text 0x800BC5D8..0x800BC738: fn_800BC5D8, creates a 0x60-byte
// temporary igObject, reads one engine-configured word from it and destroys it.
// The vtable stores and releases follow the retail order (ctor: A, B, C; dtor:
// C, release +0x5C, B, A, string release +0x58, release +0x44).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_8020FD68[];
extern char lbl_80209600[];
extern char lbl_80209524[];
}

// Drops one reference (count at +4), frees the object at zero.
static void dropRef(void* p) {
    igU32* rc = (igU32*)((char*)p + 4);
    *rc -= 1;
    if ((*rc & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// As in retail, the field is read even when the allocation fails.
extern "C" void* fn_800BC5D8() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x60, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_8020FD68;
        *(void**)(obj + 0x44) = 0;
        *(void**)(obj + 0x58) = 0;
        *(void**)obj = (void*)lbl_80209600;
        *(void**)obj = (void*)lbl_80209524;
        *(void**)(obj + 0x5C) = 0;
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj == 0)
        return result;

    *(void**)obj = (void*)lbl_80209524;
    if (*(void**)(obj + 0x5C) != 0)
        dropRef(*(void**)(obj + 0x5C));
    *(void**)obj = (void*)lbl_80209600;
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
