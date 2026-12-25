// Engine unit .text 0x80062E24..0x80062E38: indexed accessor of a table.
#include "ig/ig_types.h"

extern "C" igS32 fn_80062E24(void* self, igS32 index) {
    char* table = *(char**)((char*)self + 8);
    return (*(igS32**)(table + 0x10))[index];
}
