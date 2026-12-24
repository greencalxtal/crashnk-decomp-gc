// ig unit .text 0x800CD828-0x800CD838
// Engine unit (1 function): address of 16-bit entry i of the table at +0xC
// (the second argument is unused).
#include "ig/ig_types.h"

extern "C" igU8* fn_800CD828(void* self, void* unused, igS32 i) {
    (void)unused;
    return *(igU8**)((igU8*)self + 0xC) + i * 2;
}
