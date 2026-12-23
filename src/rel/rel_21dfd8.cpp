// REL unit .text 0x21DFD8..0x21E124: vvAnimTexPaletteHelper_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_arc.h"

extern "C" {
void fn_1_21DF3C();
void fn_1_21E188();
void fn_1_21E124();
void fn_1_21E178();
void fn_1_21E2A8();
extern char lbl_1_data_316E4[];
}

extern "C" void vvAnimTexPaletteHelper_getMetaObject(FRt** out) {
    FRt* v[2];
    ArcBss* b = &lbl_1_bss_5E020;
    arcOnce(b);
    fn_80057240_out(&v[0], 0, &b->helper, (void*)fn_1_21E2A8, (void*)fn_1_21E178, (void*)fn_1_21E124,
                lbl_1_data_316E4, 0x2C, (void*)fn_1_21DF3C, 0, (void*)fn_1_21E188,
                0, 0);
    FIRE_META_RETURN(v, out)
}
