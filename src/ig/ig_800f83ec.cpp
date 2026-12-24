// ig unit .text 0x800F83EC-0x800F8488: creates a 0x4C-byte ref-counted holder, returns its word at
// lbl_802329D0->_390 and destroys it with fn_800F8488.

#include "ig/ig_object.h"

extern "C" char lbl_802157E0[];
extern "C" void* fn_800F8488(void* self, igS32 flag);

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

extern "C" igU32 fn_800F83EC() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_802157E0;
        igU32* w = (igU32*)obj;
        w[0x10 / 4] = 0;
        w[0x14 / 4] = 0;
        w[0x18 / 4] = 0;
        w[0x1C / 4] = 0;
        w[0x20 / 4] = 0;
        w[0x24 / 4] = 0;
        w[0x28 / 4] = 0;
        w[0x2C / 4] = 0;
        w[0x34 / 4] = 0;
        w[0x38 / 4] = 0;
        w[0x40 / 4] = 0;
    }
    igU32 value = *(igU32*)((igU8*)obj + lbl_802329D0->_390);
    fn_800F8488(obj, 1);
    return value;
}
