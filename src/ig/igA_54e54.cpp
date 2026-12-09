// Engine unit .text 0x80054E54..0x80054EE8: initialises an object from its
// owner: copies the owner's id, refreshes the cached values, hooks itself into
// the owner (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80054E54(void* self) {
    void* owner = ((igObjectVt0*)self)->v0x050();
    if (owner)
        *(igS16*)((char*)self + 0x10) = *(igS16*)((char*)owner + 0x12);
    else
        *(igS16*)((char*)self + 0x10) = -1;
    *(igU16*)((char*)self + 0x14) = (igU16)((igObjectVt0*)self)->v0x058();
    ((igObjectVt*)self)->v0x080(0);
    void* hook = *(void**)((char*)self + 0x1C);
    if (hook)
        *(void**)hook = self;
}
