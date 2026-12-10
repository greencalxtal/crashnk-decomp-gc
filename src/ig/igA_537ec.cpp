// Engine unit .text 0x800537EC..0x80053808: compares the words two bases
// hold at an object's offset.
#include "ig/ig_types.h"

extern "C" bool fn_800537EC(void* self, char* a, char* b) {
    igU32 off = *(igU32*)((char*)self + 8);
    return *(igU32*)(a + off) == *(igU32*)(b + off);
}
