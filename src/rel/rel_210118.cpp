// REL unit .text 0x210118..0x210264: igStreamingQueueList_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_volume.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_210264();
void fn_1_210058();
extern char lbl_1_data_2F3C4[];
extern char lbl_1_data_2F3BC[];
}

#pragma opt_propagation off
extern "C" void igStreamingQueueList_getMetaObject(Ref* out) {
    Pool5D288* pool = &lbl_1_bss_5D288;
    volumeOnce(pool);
    Ref b = fn_80057240(0, &pool->streamingQueueList, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                        (void*)fn_1_210264, lbl_1_data_2F3C4, 0x14, (void*)fn_1_210058, 0, 0, 0,
                        (void*)lbl_1_data_2F3BC);
    *out = b;
}
