// ig unit .text 0x800CD4B4-0x800CD594
// Engine unit (1 function): one-shot setup of the sub-object at +8 (created via
// fn_8005A8B4, refcount at +4 of its header) and its vtable slot 0xB4 result at +0xC.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void* fn_8005A8B4(void* self);
void fn_800590E4(void* p);
}

extern "C" igS32 fn_800CD4B4(void* self, igS32 v10, igS32 v18, igS32 flag) {
    if (FLD(void*, self, 0xC) != 0)
        return 0;
    FLD(igS32, self, 0x10) = v10;
    FLD(igS32, self, 0x14) = flag;
    FLD(igS32, self, 0x18) = v18;
    igS32 var = (flag == 0) ? v10 * 2 : v10 * 4;
    if (FLD(void*, self, 0x8) == 0) {
        void* m = fn_8005A8B4(self);
        if (m != 0)
            FLD(igS32, m, 4) += 1;
        void* old = FLD(void*, self, 0x8);
        if (old != 0) {
            FLD(igS32, old, 4) -= 1;
            if ((FLD(igU32, old, 4) & 0x7FFFFF) == 0)
                fn_800590E4(old);
        }
        FLD(void*, self, 0x8) = m;
    }
    void* obj = FLD(void*, self, 0x8);
    FLD(void*, self, 0xC) = ((void* (*)(void*, igS32))VFN(obj, 0xB4))(obj, var);
    return var;
}
