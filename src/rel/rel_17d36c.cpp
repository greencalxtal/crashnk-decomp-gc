// REL unit .text 0x17D36C..0x17D4B8: vvInstancedNodeTraversedList meta object accessor, parent igObjectList.
#include "rel/vv_instanced.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_17D4B8();
void fn_1_17D2AC();
extern char lbl_1_data_1E8A4[];
extern char lbl_1_data_1E89C[];
}

#pragma opt_propagation off
GET_META(vvInstancedNodeTraversedList_getMetaObject, 13, igObjectList_getMetaObject, fn_1_17B238, fn_1_17D4B8,
         lbl_1_data_1E8A4, 0x14, fn_1_17D2AC, 0, 0, lbl_1_data_1E89C)
