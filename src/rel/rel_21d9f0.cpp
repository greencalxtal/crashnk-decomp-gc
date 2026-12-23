// REL unit .text 0x21D9F0..0x21DB3C: vvEArcVertexPool_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21D904();
void fn_1_21DB90();
void fn_1_21DB3C();
void fn_1_ECF20();
void fn_80112058();
extern char lbl_1_data_3167C[];
}

extern "C" void vvEArcVertexPool_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->pool, (void*)fn_80112058, (void*)fn_1_ECF20, (void*)fn_1_21DB3C,
                lbl_1_data_3167C, 0x34, (void*)fn_1_21D904, 0, (void*)fn_1_21DB90,
                0, 0);
    FIRE_META_RETURN(v, out)
}
