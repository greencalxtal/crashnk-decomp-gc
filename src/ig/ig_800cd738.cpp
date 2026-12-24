// ig unit .text 0x800CD738-0x800CD79C
// Engine unit (1 function): mode-selected virtual setter on self (mode at +0x14).
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_800CD738(void* self, igU32 a, igU32 b) {
    igS32 mode = FLD(igS32, self, 0x14);
    if (mode == 1)
        ((void (*)(void*, igU32, igU32))VFN(self, 0x6C))(self, a, b);
    else if (mode == 0)
        ((void (*)(void*, igU16, igU16))VFN(self, 0x68))(self, (igU16)a, (igU16)b);
}
