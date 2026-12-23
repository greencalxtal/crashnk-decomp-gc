// main_rel unit .text 0x20DD70-0x20DECC: vvIRocketTrail_getMetaObject.
#include "ig/ig_twins.h"

// Static local of the meta registry with its guard.
struct Pool5CDB0 {
    unsigned char pad0[0x45D];
    unsigned char flag;        // 0x45D
    signed char guard;         // 0x45E
    unsigned char pad45F[0x4B4 - 0x45F];
    igMetaObject* slot;        // 0x4B4
};
extern "C" Pool5CDB0 lbl_1_bss_5CDB0;
static inline void metaOnce(Pool5CDB0* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" {
void vvInstancedNode_getMetaObject(igMetaObject**);
void fn_1_20DF20();
void fn_1_20DECC();
void* fn_1_20DC28();
void fn_1_X0020DF30();
void fn_1_20E088();
extern char lbl_1_data_2EDDC[];
extern char lbl_1_data_2EDD4[];
}

extern "C" void vvIRocketTrail_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    Pool5CDB0* pool = &lbl_1_bss_5CDB0;
    metaOnce(pool);
    fn_80057240(&v[0], 0, &pool->slot, vvInstancedNode_getMetaObject, (igU32 (*)())fn_1_20DF20,
                (igMetaObject* (*)())fn_1_20DECC, lbl_1_data_2EDDC, 0x50, (void*)fn_1_20DC28, 0,
                (void*)fn_1_X0020DF30, (void*)fn_1_20E088, lbl_1_data_2EDD4);
    IG_META_RETURN(v, out)
}
