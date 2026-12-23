// main_rel unit .text 0x211F64-0x211FCC
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_particle.h"

extern "C" char lbl_1_data_309A0[];

struct Waveform : ObjBase {
    u8 pad8[0x60 - 8];
    Waveform() { vt = (void**)lbl_1_data_309A0; }
};

extern "C" s32 fn_1_211F64() {
    Waveform* p = new Waveform;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
