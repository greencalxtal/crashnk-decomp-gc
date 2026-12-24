// Engine unit .text 0x800BB380..0x800BB530: default-value instance of
// igExternalImageEntry (0x2C bytes, four strings).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_801F2F50[];
extern "C" char lbl_801F57A8[];
extern "C" char lbl_80209404[];

struct ImageEntryInstance {
    void* vtable;
    igU32 refCount;
    igStringRef name; /* +0x08 */
    igU8 _0C[0x1C - 0x0C];
    igStringRef _1C;
    igStringRef _20;
    igU8 _24[4];
    igStringRef _28;
};

extern "C" void* fn_800BB380() {
    ImageEntryInstance* obj = (ImageEntryInstance*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = __vt__13igNamedObject;
        obj->name._p = 0;
        obj->vtable = lbl_801F2F50;
        obj->vtable = lbl_801F57A8;
        obj->_1C._p = 0;
        obj->_20._p = 0;
        obj->_28._p = 0;
        obj->vtable = lbl_80209404;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vtable = lbl_80209404;
        if (obj) {
            obj->vtable = lbl_801F57A8;
            obj->_28.~igStringRef();
            obj->_20.~igStringRef();
            obj->_1C.~igStringRef();
            if (obj) {
                obj->vtable = lbl_801F2F50;
                if (obj) {
                    obj->vtable = __vt__13igNamedObject;
                    obj->name.~igStringRef();
                }
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
