// Engine unit .text 0x800C71E8..0x800C732C (fn_800C71E8): builds a temporary
// 0x30-byte named object, reads the default-value slot at lbl_802329D0->_390
// from it, then releases its +0x24 object, its +0x10 and +0x8 strings and
// deletes it. Same shape as fn_8006A100 (temporary object, slot value).
// Equivalent, not matching: the retail code first stores __vt__13igNamedObject
// and then overwrites it with lbl_8020D784 (a dead store, dropped here); when
// the allocation fails retail reads the slot from address `_390`, here 0.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_8020D784[];
void __dl__8igObjectFPv(void* self);
}

/* Releases a reference-counted string whose data pointer is `p`: the
 * header sits 8 bytes before it, and the block is freed on the last release. */
static void releaseString(void* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)((igU8*)p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" igU32 fn_800C71E8(void) {
    igU8* obj = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x30, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = __vt__13igNamedObject;
        *(void**)(obj + 0x8) = 0;
        *(void**)obj = lbl_8020D784;
        *(void**)(obj + 0x10) = 0;
        *(void**)(obj + 0x24) = 0;
    }
    igU32 value = *(igU32*)(obj + lbl_802329D0->_390); // retail loads before the null test
    if (!obj)
        return value;

    igObject* held = *(igObject**)(obj + 0x24);
    if (held)
        held->release();
    releaseString(*(void**)(obj + 0x10));
    *(void**)obj = __vt__13igNamedObject;
    releaseString(*(void**)(obj + 0x8));
    __dl__8igObjectFPv(obj);
    return value;
}
