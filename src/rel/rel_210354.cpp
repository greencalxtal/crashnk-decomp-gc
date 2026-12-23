// REL unit .text 0x210354..0x210448: default-word probe of igStreamingQueue (0x1C bytes).
#include "rel/vv_volume.h"

extern "C" char lbl_1_data_30254[];

struct StreamingQueue : ObjBase {
    u32 a8;  // 0x08
    u8 padC[0x14 - 0xC];
    RefT r14, r18;
    StreamingQueue() {
        vt = (void**)lbl_1_data_30254;
        a8 = 0;
        r14.p = 0;
        r18.p = 0;
    }
    ~StreamingQueue() { vt = (void**)lbl_1_data_30254; }
};

extern "C" u32 fn_1_210354() {
    StreamingQueue* obj = new StreamingQueue;
    u32 value = *(u32*)((char*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
