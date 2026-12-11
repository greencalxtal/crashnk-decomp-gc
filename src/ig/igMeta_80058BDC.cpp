// Engine unit .text 0x80058BDC..0x80058CAC: resets an engine object and
// refreshes its bookkeeping record (fn_80058BDC).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80046340(void* owner, void* object);

struct Holder {
    igU8 _00[0x2C];
    igS32 count;    // +0x2C
    void* owner;    // +0x30
};

extern "C" void fn_80058BDC(void* self, void* other) {
    if (other && *(void**)((char*)other + 0x3C))
        ((igObjectVt0*)self)->v0x048();
    ((igObjectVt*)self)->v0x008((void*)0);
    ((igObjectVt*)self)->v0x030((void*)0);
    ((igObjectVt*)self)->v0x020((void*)1);
    Holder* holder = (Holder*)((igObjectVt*)self)->v0x04C(self);
    if (holder) {
        holder->count++;
        if (holder->owner)
            fn_80046340(holder->owner, self);
    }
}
