// REL unit .text 0x1F3C48..0x1F3CB0: instantiate helper of vvFireWork.
// Allocates the 0x10-byte object, runs the igObject constructor, installs the
// class vtable lbl_1_data_2BBE8, reads the word at the global offset
// lbl_802329D0->off and destroys the object (no null check on the read:
// retail loads through the allocation result).
#include "rel/vv_particle.h"

extern "C" void* lbl_1_data_2BBE8[];

struct FireWorkObj : ObjBase {
    u32 pad8, padC;
    FireWorkObj() { vt = lbl_1_data_2BBE8; }
};

extern "C" s32 fn_1_1F3C48() {
    FireWorkObj* p = new FireWorkObj;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
