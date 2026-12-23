// REL unit .text 0x1E562C..0x1E5778: vv3rdBufferSystem_getMetaObject.
// Builds the class meta object once through fn_80057240 and hands back a
// counted reference.
#include "rel/vv_particle.h"

extern "C" {
void fn_80058D54();
void fn_1_17D784();
void fn_1_1E5778();
void fn_1_1E57CC();
extern char lbl_1_data_29C18[];
extern char lbl_1_data_29C38[];  // "vv3rdBufferSystem"
extern Pool5F900 lbl_1_bss_56258;
}

#pragma opt_propagation off
extern "C" void vv3rdBufferSystem_getMetaObject(Ref* out) {
    Pool5F900* pool = &lbl_1_bss_56258;
    metaOnce(pool);
    Ref b = fn_80057240(1, &pool->slots[3], (void*)fn_80058D54, (void*)fn_1_17D784, (void*)fn_1_1E5778,
                        lbl_1_data_29C38, 0x6C, 0, 0, (void*)fn_1_1E57CC, 0, (void*)lbl_1_data_29C18);
    *out = b;
}
