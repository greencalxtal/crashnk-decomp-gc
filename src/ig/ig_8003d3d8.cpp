// Engine unit .text 0x8003D3D8..0x8003D534: igGamecubeSemaphore state, destruct and instance creation.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[];
extern "C" char lbl_801F6928[];
extern "C" char lbl_801F6820[];
extern "C" void fn_80058A5C(void* self);

class Semaphore : public igObject {
public:
    virtual void v50();
    virtual igResult close(); /* +0x54 */
    virtual igU8 isOpen();    /* +0x58 */

    igStringRef name; /* +0x08 */
    igU8 _0C[8];
    igU8 _14;         /* initialised */
};

extern "C" igU8 fn_8003D3D8(Semaphore* self) {
    return self->_14;
}

extern "C" void fn_8003D3E0(Semaphore* self) {
    if (self->isOpen())
        self->close();
    fn_80058A5C(self);
}

struct NamedInstance {
    void* vtable;
    igU32 refCount;
    igStringRef name;
};

extern "C" void* fn_8003D440() {
    NamedInstance* obj = (NamedInstance*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = __vt__13igNamedObject;
        *(void**)&obj->name = 0;
        obj->vtable = lbl_801F6928;
        obj->vtable = lbl_801F6820;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        obj->vtable = lbl_801F6820;
        if (obj) {
            obj->vtable = lbl_801F6928;
            if (obj) {
                obj->vtable = __vt__13igNamedObject;
                obj->name.~igStringRef();
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
