// Engine unit .text 0x80060E8C..0x80060ED8: clears an element of an array.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* memset(void*, igS32, igU32);

extern "C" void fn_80060E8C(void* self, char* dst) {
    char* element = dst + *(igS32*)((char*)self + 8);
    igU32 count = (igU16)(igU32)((igObjectVt0*)self)->v0x058();
    memset(element, 0, count);
}
