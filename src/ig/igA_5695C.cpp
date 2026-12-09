// Engine unit .text 0x8005695C..0x800569A0: linked-list helpers.
#include "ig/ig_types.h"

extern "C" igS32 fn_8005695C(void* self, void* target) {
    void* p = self;
    while (p) {
        if (target == p)
            return 1;
        p = *(void**)((char*)p + 0x38);
    }
    return 0;
}

extern "C" igS32 fn_80056984(void* self) {
    void* p = *(void**)((char*)self + 0x34);
    if (!p)
        return 0;
    return *(igS32*)((char*)p + 0xC);
}
