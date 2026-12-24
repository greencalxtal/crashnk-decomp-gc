// Engine unit .text 0x800C5908..0x800C5A18 (fn_800C5908, 1 function).
// Builds a 0x14-byte igNamedObject temporary (vtable, +8 name, +0x10 refcounted
// ref), reads the default-value slot (+0x390 of the engine globals) from it, then
// destroys it. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_8020CDB8[];

struct Temp5908 {
    void* vt;          /* 0x00 */
    igU32 rc;          /* 0x04 */
    igStringRef name;  /* 0x08 */
    igU8 _0C[4];
    void* ref;         /* 0x10 */
};

/* Refcount at +4 of a refcounted object, freed through fn_800590E4 at zero. */
static void release5908(void* p) {
    if (p) {
        igU32* rc = (igU32*)((igU8*)p + 4);
        *rc -= 1;
        if (!(*rc & 0x7FFFFF))
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_800C5908() {
    Temp5908* obj = (Temp5908*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_8020CDB8;
        obj->ref = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_8020CDB8;
        if (&obj->ref != 0)
            release5908(obj->ref);
    }
    if (obj) {
        obj->vt = __vt__13igNamedObject;
        if (&obj->name != 0)
            obj->name.~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
