// Engine unit .text 0x800569A8..0x800569BC: indexed accessor of a table.
#include "ig/ig_types.h"

extern "C" igS32 fn_800569A8(void* self, igS32 index) {
    char* table = *(char**)((char*)self + 0x34);
    return *(igS32*)(table + 8 + index * 4);
}
