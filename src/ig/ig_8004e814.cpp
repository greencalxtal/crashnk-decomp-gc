// ig unit .text 0x8004E814-0x8004E878: when flags is 0 or shares a bit with lbl_801F8C70, calls slot 0x5C of the
// object that self's 0x134 slot returns.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU32 lbl_801F8C70;

extern "C" void fn_8004E814(void* self, void* a, igU32 flags, igS32 c) {
    if (flags == 0 || (flags & lbl_801F8C70)) {
        void* obj = ((void* (*)(void*))VFN(self, 0x134))(self);
        if (obj)
            ((void (*)(void*, void*, igS32))VFN(obj, 0x5C))(obj, a, c + 1);
    }
}
