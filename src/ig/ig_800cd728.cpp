// ig unit .text 0x800CD728-0x800CD738
// Engine unit (1 function): 32-bit store into the table at +0xC.
#include "ig/ig_types.h"

extern "C" void fn_800CD728(void* self, igS32 i, igS32 v) {
    *(igS32*)(*(igU8**)((igU8*)self + 0xC) + i * 4) = v;
}
