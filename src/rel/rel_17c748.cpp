// REL unit .text 0x17C748..0x17C894: vvInstancedNodeList meta object accessor, parent igObjectList.
#include "rel/vv_instanced.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_17C894();
void fn_1_17C688();
extern char lbl_1_data_1E7CC[];
extern char lbl_1_data_1E7C4[];
}

#pragma opt_propagation off
GET_META(vvInstancedNodeList_getMetaObject, 6, igObjectList_getMetaObject, fn_1_17B238, fn_1_17C894,
         lbl_1_data_1E7CC, 0x14, fn_1_17C688, 0, 0, lbl_1_data_1E7C4)
