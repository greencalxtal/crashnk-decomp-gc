// igGamecubeThread: use a caller-supplied stack (+0x2D marks it as not owned).
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8005A814(void* self, void* block);

extern "C" igResult fn_8003E9F0(void* self, void* stack, igU32 size) {
    if (!((igU8(*)(void*))VF(self, 0x74))(self)) {
        if (!FLD(igU8, self, 0x2D) && FLD(void*, self, 0x20))
            fn_8005A814(self, FLD(void*, self, 0x20));
        FLD(void*, self, 0x20) = stack;
        FLD(igU8, self, 0x2D) = 1;
        FLD(igU32, self, 0x24) = size;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
