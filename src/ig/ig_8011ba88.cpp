// Engine unit .text 0x8011BA88..0x8011BB78 (fn_8011BA88): default-value getter
// of a class. Same shape as fn_80169398 (ig_80169398.cpp).

#include "ig/ig_twins.h"

extern "C" char lbl_80219C14[];
extern "C" void fn_800590E4(igObject* object);

/* Drops one reference of p (count at +4, destroyed at zero). */
static inline void release_ref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 0x4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_8011BA88() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x40, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80219C14;
        *(void**)((char*)obj + 0xC) = 0;
        *(void**)((char*)obj + 0x24) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80219C14;
        release_ref(*(void**)((char*)obj + 0x24));
        release_ref(*(void**)((char*)obj + 0xC));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
