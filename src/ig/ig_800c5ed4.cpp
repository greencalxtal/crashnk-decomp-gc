// Engine unit .text 0x800C5ED4..0x800C5FF0 (fn_800C5ED4, 1 function).
// Builds a 0x38-byte engine temporary (base ctor fn_80055B50, two vtables, a
// refcounted ref at +0x34 and a name at +0x0C), reads the default-value slot
// (+0x390 of the engine globals) and destroys it. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" void fn_80055B50(void* self);
extern "C" char lbl_801F1534[];
extern "C" char lbl_801F9E10[];
extern "C" char lbl_8020CF64[];

struct Temp5ED4 {
    void* vt;          /* 0x00 */
    igU32 rc;          /* 0x04 */
    igU8 _08[4];
    igStringRef name;  /* 0x0C */
    igU8 _10[0x24];
    void* ref;         /* 0x34 */
};

/* Refcount at +4 of a refcounted object, freed through fn_800590E4 at zero. */
static void release5ED4(void* p) {
    if (p) {
        igU32* rc = (igU32*)((igU8*)p + 4);
        *rc -= 1;
        if (!(*rc & 0x7FFFFF))
            fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_800C5ED4() {
    Temp5ED4* obj = (Temp5ED4*)__nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (obj) {
        fn_80055B50(obj);
        obj->vt = lbl_801F1534;
        obj->ref = 0;
        obj->vt = lbl_8020CF64;
    }
    /* Read is unconditional in retail: a null obj reads the low-memory slot. */
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vt = lbl_801F1534;
        if (&obj->ref != 0)
            release5ED4(obj->ref);
    }
    if (obj) {
        obj->vt = lbl_801F9E10;
        if (&obj->name != 0)
            obj->name.~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
