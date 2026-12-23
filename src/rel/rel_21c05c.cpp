// REL unit: vvEArcList_getMetaObject, the class meta object accessor.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21BF9C();
void igObjectList_getMetaObject();
void fn_1_17B238();
void fn_1_21C1A8();
extern char lbl_1_data_31308[];
extern char lbl_1_data_31310[];
}

extern "C" void vvEArcList_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, (u8*)b + 0x488, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238, (void*)fn_1_21C1A8,
                lbl_1_data_31310, 0x14, (void*)fn_1_21BF9C, 0, (void*)0, 0, lbl_1_data_31308);
    FIRE_META_RETURN(v, out)
}
