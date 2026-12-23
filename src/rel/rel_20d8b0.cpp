// main_rel unit .text 0x20D8B0-0x20DA04: vvRocketTrail_getMetaObject.
#include "ig/ig_twins.h"

// Static local of the meta registry with its guard.
struct Pool5CDB0 {
    unsigned char pad0[0x45D];
    unsigned char flag;        // 0x45D
    signed char guard;         // 0x45E
    unsigned char pad45F[0x474 - 0x45F];
    igMetaObject* slot;        // 0x474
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
void vvSSSpriteGroup2_getMetaObject(igMetaObject**);
void fn_1_201C04();
void fn_1_20DA04();
void* fn_1_20D74C();
void fn_1_X0020DA58();
void fn_1_20DC08();
extern char lbl_1_data_2EC20[];

}

extern "C" void vvRocketTrail_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    Pool5CDB0* pool = &lbl_1_bss_5CDB0;
    metaOnce(pool);
    fn_80057240(&v[0], 0, &pool->slot, vvSSSpriteGroup2_getMetaObject, (igU32 (*)())fn_1_201C04,
                (igMetaObject* (*)())fn_1_20DA04, lbl_1_data_2EC20, 0xA8, (void*)fn_1_20D74C, 0,
                (void*)fn_1_X0020DA58, (void*)fn_1_20DC08, 0);
    IG_META_RETURN(v, out)
}
