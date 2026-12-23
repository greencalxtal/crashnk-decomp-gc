// REL unit .text 0x17CC18..0x17CD74: vvInstancedNode meta object accessor, parent igGroup.
#include "rel/vv_instanced.h"

extern "C" {
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_17CD74();
void fn_1_17C928();
void fn_1_17CDC8();
void fn_1_17CF54();
extern char lbl_1_data_1E7F0[];
extern char lbl_1_data_1E7E0[];
}

#pragma opt_propagation off
GET_META(vvInstancedNode_getMetaObject, 7, igGroup_getMetaObject, fn_1_E9364, fn_1_17CD74,
         lbl_1_data_1E7F0, 0x34, fn_1_17C928, fn_1_17CDC8, fn_1_17CF54, lbl_1_data_1E7E0)
