// Engine unit .text 0x80055224..0x80055258: copies an element between arrays.
#include "ig/ig_types.h"

extern "C" void* memcpy(void*, const void*, igU32);

extern "C" void fn_80055224(void* self, void* dst, void* src) {
    igS32 off = *(igS32*)((char*)self + 8);
    memcpy((char*)dst + off, (char*)src + off, *(igU16*)((char*)self + 0x14));
}
