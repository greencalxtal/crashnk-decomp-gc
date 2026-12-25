// ig unit .text 0x8004B15C-0x8004B198
// Engine unit: aligned allocation from the pool at lbl_802334E4.
#include "ig/ig_types.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void* lbl_802334E4;

extern "C" void* fn_8004B15C(igU32 size, igU32 align) {
    return ((void* (*)(void*, igU32, igU32))VFN(lbl_802334E4, 0xB8))(lbl_802334E4, size, align);
}
