// REL unit .text 0x1DCA98..0x1DCBF4 (VV rendering: vvWRippleStorage meta object accessor, parent igGroup).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_particle.h"

struct Pool546C0 {
    u8 pad0[0x31D];
    u8 flag;    // 0x31D
    s8 guard;   // 0x31E
    u8 pad31F[0x338 - 0x31F];
    u32 slot338;    // 0x338
};

extern "C" {
extern Pool546C0 lbl_1_bss_546C0;
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_1DCBF4();
s32 fn_1_1DC894();
void fn_1_1DCC48();
void fn_1_1DCE4C();
extern char lbl_1_data_28680[];
extern char lbl_1_data_28688[];
}

static inline void regOnce(Pool546C0* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#pragma opt_propagation off
extern "C" void vvWRippleStorage_getMetaObject(Ref* out) {
    Pool546C0* pool = &lbl_1_bss_546C0;
    regOnce(pool);
    Ref r = fn_80057240(0, &pool->slot338, (void*)igGroup_getMetaObject, (void*)fn_1_E9364, (void*)fn_1_1DCBF4,
                        lbl_1_data_28688, 0x5C, (void*)fn_1_1DC894, 0, (void*)fn_1_1DCC48, (void*)fn_1_1DCE4C,
                        lbl_1_data_28680);
    *out = r;
}
