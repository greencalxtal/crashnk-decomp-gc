// ig unit .text 0x800CD7BC-0x800CD828
// Engine unit (1 function): mode-selected virtual getter on self (mode at +0x14).
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" igU32 fn_800CD7BC(void* self, igU32 a, igU32 b) {
    igS32 mode = FLD(igS32, self, 0x14);
    if (mode == 1)
        return ((igU32 (*)(void*, igU32, igU32))VFN(self, 0x78))(self, a, b);
    if (mode == 0)
        return (igU16)((igU32 (*)(void*, igU16))VFN(self, 0x74))(self, (igU16)a);
    return 0;
}
