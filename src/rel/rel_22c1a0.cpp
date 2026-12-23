// REL unit .text 0x22C1A0..0x22C22C: meta fields of vvLightStateSet.
// fn_80056B18 takes the meta object alone (retail leaves a stale high half in r4).
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
void fn_80045A94(void* f, int a);
extern void* lbl_1_bss_60954[];
extern char lbl_1_data_33008[];
}

static inline void* loadMeta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_X0022C1A0() {
    void* m = loadMeta(lbl_1_bss_60954);
    char* str = lbl_1_data_33008;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xE4, 1);
    fn_80045A94(fn_80056674(m, idx), 2);
    fn_80056738(m, str + 0xE8, str + 0xEC, str + 0xF0, idx);
}
#pragma opt_propagation reset
