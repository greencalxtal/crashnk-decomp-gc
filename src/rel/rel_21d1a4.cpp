// REL unit .text 0x21D1A4..0x21D300: vvIEArcGroup_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21CF88();
void fn_1_21D354();
void fn_1_21D300();
void fn_1_21D5A4();
void fn_1_20DF20();
void vvInstancedNode_getMetaObject();
extern char lbl_1_data_315A8[];
extern char lbl_1_data_31594[];
}

extern "C" void vvIEArcGroup_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->group, (void*)vvInstancedNode_getMetaObject, (void*)fn_1_20DF20, (void*)fn_1_21D300,
                lbl_1_data_315A8, 0x5C, (void*)fn_1_21CF88, 0, (void*)fn_1_21D354,
                (void*)fn_1_21D5A4, lbl_1_data_31594);
    FIRE_META_RETURN(v, out)
}
