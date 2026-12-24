// ig unit .text 0x801679BC-0x80167CF4 (2 functions): fn_801679BC creates a
// ref-counted holder (0x70 bytes, vtable lbl_80224604, eleven igObject
// references at +0x08..+0x30 and one at +0x68) and returns the word the engine
// globals name (+0x390) read from it; fn_80167A5C releases the references and
// frees the holder when its flag is positive. Both are the IG_CREATE shape of
// ig_twins.h with the release sequence of the destructor inlined.

#include "ig/ig_object.h"

extern "C" char lbl_80224604[];

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

/* Drops the reference stored at `off`; the field itself is not cleared. The
 * retail code tests the field's address before loading it. */
#define DROP_REF(OFF)                                  \
    if ((igU8*)obj + (OFF)) {                          \
        igObject* p = *(igObject**)((igU8*)obj + (OFF)); \
        if (p)                                         \
            p->release();                              \
    }

/* Destructor: resets the vtable, releases the references in the retail order
 * (+0x68, then +0x30 down to +0x08), frees the holder when flag > 0. The
 * retail code also tests `&field != 0` before each load; that is always true. */
extern "C" void* fn_80167A5C(void* self, igS32 flag) {
    igS16 keep = (igS16)flag;
    igObject* obj = (igObject*)self;
    if (!obj)
        return self;
    *(void**)obj = lbl_80224604;
    DROP_REF(0x68)
    DROP_REF(0x30)
    DROP_REF(0x2C)
    DROP_REF(0x28)
    DROP_REF(0x24)
    DROP_REF(0x20)
    DROP_REF(0x1C)
    DROP_REF(0x18)
    DROP_REF(0x14)
    DROP_REF(0x10)
    DROP_REF(0x0C)
    DROP_REF(0x08)
    if (keep > 0)
        __dl__8igObjectFPv(obj);
    return self;
}

/* Creates the holder, returns the word the engine globals name at +0x390 of
 * it. The read happens before the destructor call, as in retail, and with a
 * null holder it reads from the low address (retail behaviour). */
extern "C" void* fn_801679BC() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x70, 0);
    void* result;
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80224604;
        igU32* w = (igU32*)obj;
        w[2] = 0;
        w[3] = 0;
        w[4] = 0;
        w[5] = 0;
        w[6] = 0;
        w[7] = 0;
        w[8] = 0;
        w[9] = 0;
        w[10] = 0;
        w[11] = 0;
        w[12] = 0;
        w[0x68 / 4] = 0;
    }
    result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    fn_80167A5C(obj, 1);
    return result;
}
