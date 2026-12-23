// REL unit: vvEArcGroup_getMetaObject, the class meta object accessor.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21C5F0();
void vvEArcVertexPool_getMetaObject();
void fn_1_21CC14();
void fn_1_21CBC0();
void fn_1_21CC24();
void fn_1_21CF48();
extern char lbl_1_data_31414[];
extern char lbl_1_data_31430[];
}

extern "C" void vvEArcGroup_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, (u8*)b + 0x4C8, (void*)vvEArcVertexPool_getMetaObject, (void*)fn_1_21CC14, (void*)fn_1_21CBC0,
                lbl_1_data_31430, 0x70, (void*)fn_1_21C5F0, 0, (void*)fn_1_21CC24, (void*)fn_1_21CF48, lbl_1_data_31414);
    FIRE_META_RETURN(v, out)
}
