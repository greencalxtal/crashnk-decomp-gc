// main_rel unit .text 0x21A3C0-0x21A514
// vvBillboard_getMetaObject.
#include "ig/ig_twins.h"

// First use of the meta registry: a static local with a guard.
struct Pool5D580 {
    unsigned char pad0[0x361];
    unsigned char flag; // 0x361
    signed char guard; // 0x362
    unsigned char pad363[0x3D8 - 0x363];
    igMetaObject* slot;    // 0x3D8
};
extern "C" Pool5D580 lbl_1_bss_5D580;
static inline void metaOnce(Pool5D580* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" {
void fn_1_21A188();
void fn_1_21A514();
void fn_1_21A568();
void fn_1_21A578();
void fn_1_21A594();
void igBillboard_getMetaObject(igMetaObject**);
extern char lbl_1_data_30DC0[];
}

extern "C" void vvBillboard_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    Pool5D580* pool = &lbl_1_bss_5D580;
    metaOnce(pool);
    fn_80057240(&v[0], 0, &pool->slot, igBillboard_getMetaObject, (igU32 (*)())fn_1_21A568,
                (igMetaObject* (*)())fn_1_21A514, lbl_1_data_30DC0, 0x40, (void*)fn_1_21A188, 0,
                (void*)fn_1_21A578, (void*)fn_1_21A594, 0);
    IG_META_RETURN(v, out)
}
