// ig unit .text 0x800392F8-0x8003935C: poll vtable slot 0x78 until it returns the wanted byte or -1.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_800392F8(void* self, igS32 c) {
    signed char want = (signed char)c;
    signed char got;
    do {
        got = (signed char)(igU32)((igObjectVt*)self)->v0x078((void*)c);
    } while (got != want && got != -1);
}
