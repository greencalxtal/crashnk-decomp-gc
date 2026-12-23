// REL unit .text 0x17C4E8..0x17C634: igTransformSourceList meta object accessor, parent igObjectList.
#include "rel/vv_instanced.h"

extern "C" {
void igObjectList_getMetaObject(Ref* out);
void fn_1_17B238();
void fn_1_17C634();
void fn_1_17C428();
extern char lbl_1_data_1E7AC[];
extern char lbl_1_data_1E7A4[];
}

#pragma opt_propagation off
GET_META(igTransformSourceList_getMetaObject, 4, igObjectList_getMetaObject, fn_1_17B238, fn_1_17C634,
         lbl_1_data_1E7AC, 0x14, fn_1_17C428, 0, 0, lbl_1_data_1E7A4)
