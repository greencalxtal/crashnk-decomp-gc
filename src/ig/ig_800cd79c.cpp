// ig unit .text 0x800CD79C-0x800CD7AC
// Engine unit (1 function): 16-bit load from the table at +0xC.
#include "ig/ig_types.h"

extern "C" igU16 fn_800CD79C(void* self, igS32 i) {
    return *(igU16*)(*(igU8**)((igU8*)self + 0xC) + i * 2);
}
