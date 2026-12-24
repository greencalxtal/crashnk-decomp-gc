// igGamecubeThread: request the thread to end.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void fn_8003E144(void* self);

extern "C" igResult fn_8003E288(void* self) {
    if (FLD(igU8, self, 0x2C))
        return lbl_802339DC;
    if (FLD(igU8, self, 0x34) && !FLD(igU8, self, 0x36)) {
        FLD(igU8, self, 0x35) = 1;
        return lbl_802339D8;
    }
    fn_8003E144(self);
    return lbl_802339D8;
}
