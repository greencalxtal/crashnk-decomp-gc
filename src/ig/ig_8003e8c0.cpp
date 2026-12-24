// igGamecubeThread: free the owned stack, set the entry parameter (+0x28).
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8005A814(void* self, void* block);

extern "C" void fn_8003E8C0(void* self) {
    if (!FLD(igU8, self, 0x2D) && FLD(void*, self, 0x20))
        fn_8005A814(self, FLD(void*, self, 0x20));
}

extern "C" igResult fn_8003E8F8(void* self, void* value) {
    if (!((igU8(*)(void*))VF(self, 0x74))(self)) {
        FLD(void*, self, 0x28) = value;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
