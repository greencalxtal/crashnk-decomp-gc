// ig unit .text 0x800CD718-0x800CD728
// Engine unit (1 function): 16-bit store into the table at +0xC.
#include "ig/ig_types.h"

extern "C" void fn_800CD718(void* self, igS32 i, igU16 v) {
    *(igU16*)(*(igU8**)((igU8*)self + 0xC) + i * 2) = v;
}
