// Engine unit .text 0x801433C0..0x801433E8 (fn_801433C0 count, fn_801433D0 id lookup).
// Both read the id array through self->_10->_24 (the header of the owner's list).
#include "ig/ig_twins.h"

extern "C" igU32 fn_801433C0(void* self) {
    void* owner = *(void**)((char*)self + 0x10);
    void* hdr = *(void**)((char*)owner + 0x24);
    return *(igU32*)((char*)hdr + 8);
}

extern "C" igU32 fn_801433D0(void* self, igU32 index) {
    void* owner = *(void**)((char*)self + 0x10);
    void* hdr = *(void**)((char*)owner + 0x24);
    igU32* ids = *(igU32**)((char*)hdr + 0x10);
    return ids[index];
}
