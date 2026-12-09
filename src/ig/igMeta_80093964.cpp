// Engine unit .text 0x80093964..0x800939EC: instance creation of a class
// with a vtable chain, a sub-object constructor and immediate delete
// (retail fn_80093964, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_801FE974[];
extern "C" char lbl_80201E38[];
extern "C" void __ct__8igObjectFv(void* p);
extern "C" void fn_800A66FC(void* p);

extern "C" void* fn_80093964() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x4C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_801FEB08;
        *(void**)obj = lbl_801FE974;
        *(void**)obj = lbl_80201E38;
        fn_800A66FC((char*)obj + 0xC);
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return result;
}
