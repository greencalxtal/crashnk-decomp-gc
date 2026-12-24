// igGamecubeThread: allocate an owned stack of the given size.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8005A814(void* self, void* block);
extern "C" void* fn_8005A688(void* self, igU32 size, igU32 align);

extern "C" igResult fn_8003EA9C(void* self, igU32 size) {
    if (!((igU8(*)(void*))VF(self, 0x74))(self)) {
        FLD(igU32, self, 0x24) = size;
        if (!FLD(igU8, self, 0x2D) && FLD(void*, self, 0x20))
            fn_8005A814(self, FLD(void*, self, 0x20));
        FLD(igU8, self, 0x2D) = 0;
        igU16 align = ((igU16(*)(void*))VF(self, 0x9C))(self);
        FLD(void*, self, 0x20) = fn_8005A688(self, FLD(igU32, self, 0x24), align);
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
