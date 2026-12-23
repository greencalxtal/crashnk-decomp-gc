// REL unit .text 0x17EF38..0x17F094: vvActors_getMetaObject meta object accessor, parent igGroup.
#include "rel/vv_instanced.h"

extern "C" {
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_17F094();
void fn_1_17ED24();
void fn_1_17F0E8();
void fn_1_17F1B4();
extern char lbl_1_data_1EEB8[];
extern char lbl_1_data_1EEB0[];
}

GET_META(vvActors_getMetaObject, 65, igGroup_getMetaObject, fn_1_E9364, fn_1_17F094,
         lbl_1_data_1EEB8, 0x24, fn_1_17ED24, fn_1_17F0E8, fn_1_17F1B4, lbl_1_data_1EEB0)
