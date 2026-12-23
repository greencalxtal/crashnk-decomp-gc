// REL unit .text 0x17F9EC..0x17FB38: igSwitchList_getMetaObject meta object accessor, parent igObjectList.
#include "rel/vv_instanced.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_17FB38();
void fn_1_17F92C();
extern char lbl_1_data_1EF64[];
extern char lbl_1_data_1EF5C[];
}

#pragma opt_propagation off
GET_META(igSwitchList_getMetaObject, 71, igObjectList_getMetaObject, fn_1_17B238, fn_1_17FB38,
         lbl_1_data_1EF64, 0x14, fn_1_17F92C, 0, 0, lbl_1_data_1EF5C)
