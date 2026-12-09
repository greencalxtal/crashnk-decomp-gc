// Engine unit .text 0x8005B1E8..0x8005B27C: serialises an object through two
// vtable slots.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" igS32 fn_80059848(igS32, igS32, void*, igU32, igU8);

extern "C" void fn_8005B1E8(void* self, void* object) {
    igS32 offset = *(igS32*)((char*)self + 0x18);
    igS32 n = (igS32)(igU32)((igObjectVt0*)object)->v0x060();
    igU8 flag = *(igU8*)((char*)object + 0x94);
    igS32 m = fn_80059848(offset, n, object, *(igU32*)((char*)object + 0xAC), flag);
    igS32 k = (igS32)(igU32)((igObjectVt0*)object)->v0x060();
    ((igObjectVt*)object)->v0x05C((void*)(k + m));
}
