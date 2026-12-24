// ig unit .text 0x800CD7AC-0x800CD7BC
// Engine unit (1 function): 32-bit load from the table at +0xC.
#include "ig/ig_types.h"

extern "C" igS32 fn_800CD7AC(void* self, igS32 i) {
    return *(igS32*)(*(igU8**)((igU8*)self + 0xC) + i * 4);
}
