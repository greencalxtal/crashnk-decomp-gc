// igGamecubeThread: set the field at +0x1C while the thread is not running.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" igResult fn_8003E974(void* self, igU32 value) {
    if (!((igU8(*)(void*))VF(self, 0x74))(self)) {
        FLD(igU32, self, 0x1C) = value;
        return lbl_802339D8;
    }
    return lbl_802339DC;
}
