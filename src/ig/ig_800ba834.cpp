// Engine unit .text 0x800BA834..0x800BA928: default-value instance of a named
// class (0x1C bytes). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_80209050[];
extern "C" char lbl_802091F4[];

struct NamedInstance {
    void* vtable;
    igU32 refCount;
    igStringRef name;
};

extern "C" void* fn_800BA834() {
    NamedInstance* obj = (NamedInstance*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = __vt__13igNamedObject;
        *(void**)&obj->name = 0;
        obj->vtable = lbl_80209050;
        obj->vtable = lbl_802091F4;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vtable = lbl_802091F4;
        if (obj) {
            obj->vtable = lbl_80209050;
            if (obj) {
                obj->vtable = __vt__13igNamedObject;
                obj->name.~igStringRef();
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
