// Engine unit .text 0x80054E1C..0x80054E50: copies an element out of an array.
#include "ig/ig_types.h"

extern "C" void* memcpy(void*, const void*, igU32);

extern "C" void fn_80054E1C(void* self, void* dst) {
    igS32 off = *(igS32*)((char*)self + 8);
    memcpy((char*)dst + off, *(void**)((char*)self + 0x20),
           *(igU16*)((char*)self + 0x14));
}
