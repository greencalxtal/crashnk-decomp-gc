// Engine unit .text 0x800C68AC..0x800C69BC (fn_800C68AC, 1 function).
// Builds a 0x14-byte igNamedObject temporary (vtable, +8 name, +0x0C refcounted
// ref), reads the default-value slot (+0x390 of the engine globals) and
// destroys it. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_8020D40C[];

struct Temp68AC {
    void* vt;          /* 0x00 */
    igU32 rc;          /* 0x04 */
    igStringRef name;  /* 0x08 */
    void* ref;         /* 0x0C */
};

/* Refcount at +4 of a refcounted object, freed through fn_800590E4 at zero. */
static void release68AC(void* p) {
    if (p) {
        igU32* rc = (igU32*)((igU8*)p + 4);
        *rc -= 1;
        if (!(*rc & 0x7FFFFF))
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_800C68AC() {
    Temp68AC* obj = (Temp68AC*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vt = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vt = lbl_8020D40C;
        obj->ref = 0;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_8020D40C;
        if (&obj->ref != 0)
            release68AC(obj->ref);
    }
    if (obj) {
        obj->vt = __vt__13igNamedObject;
        if (&obj->name != 0)
            obj->name.~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
