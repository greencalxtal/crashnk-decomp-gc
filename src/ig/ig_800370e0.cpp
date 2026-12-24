// ig unit .text 0x800370E0-0x800373E4: creation and destructor of the 0x2528
// byte object with vtable lbl_801F521C and eleven igObject references.
#include "ig/ig_object.h"

extern "C" char lbl_801F521C[];

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

/* Drops the reference stored at `off`; the field itself is not cleared. */
#define DROP_REF(OFF)                                  \
    if ((igU8*)obj + (OFF)) {                          \
        igObject* p = *(igObject**)((igU8*)obj + (OFF)); \
        if (p)                                         \
            p->release();                              \
    }

extern "C" void* fn_8003717C(void* self, igS32 flag);

/* Returns the word at +0x390 (engine globals) of the new object, read before
 * the object is destroyed (retail behaviour, also with a null object). */
extern "C" void* fn_800370E0() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x2528, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_801F521C;
        igU32* w = (igU32*)obj;
        w[0x28 / 4] = 0;
        w[0x2C / 4] = 0;
        w[0x30 / 4] = 0;
        w[0x34 / 4] = 0;
        w[0x38 / 4] = 0;
        w[0x3C / 4] = 0;
        w[0x40 / 4] = 0;
        w[0x44 / 4] = 0;
        w[0x48 / 4] = 0;
        w[0x4C / 4] = 0;
        w[0x54 / 4] = 0;
    }
    void* result = *(void**)((igU8*)obj + lbl_802329D0->_390);
    fn_8003717C(obj, 1);
    return result;
}

extern "C" void* fn_8003717C(void* self, igS32 flag) {
    igS16 keep = (igS16)flag;
    igObject* obj = (igObject*)self;
    if (!obj)
        return self;
    *(void**)obj = lbl_801F521C;
    DROP_REF(0x54)
    DROP_REF(0x4C)
    DROP_REF(0x48)
    DROP_REF(0x44)
    DROP_REF(0x40)
    DROP_REF(0x3C)
    DROP_REF(0x38)
    DROP_REF(0x34)
    DROP_REF(0x30)
    DROP_REF(0x2C)
    DROP_REF(0x28)
    if (keep > 0)
        __dl__8igObjectFPv(obj);
    return self;
}
