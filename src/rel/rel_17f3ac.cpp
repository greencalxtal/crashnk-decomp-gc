// REL unit .text 0x17F3AC..0x17F4F8: vvAnimationSwitchList_getMetaObject meta object accessor, parent igObjectList.
#include "rel/vv_instanced.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_17F4F8();
void fn_1_17F2EC();
extern char lbl_1_data_1EEE4[];
extern char lbl_1_data_1EEDC[];
}

#pragma opt_propagation off
GET_META(vvAnimationSwitchList_getMetaObject, 67, igObjectList_getMetaObject, fn_1_17B238, fn_1_17F4F8,
         lbl_1_data_1EEE4, 0x14, fn_1_17F2EC, 0, 0, lbl_1_data_1EEDC)
