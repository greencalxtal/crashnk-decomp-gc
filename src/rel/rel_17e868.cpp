// REL unit .text 0x17E868..0x17E9C4: vvInstanced_getMetaObject meta object accessor, parent igGroup.
#include "rel/vv_instanced.h"

extern "C" {
void igGroup_getMetaObject(Ref* out);
void fn_1_E9364();
void fn_1_17E9C4();
void fn_1_17E620();
void fn_1_17EA18();
void fn_1_17EB38();
extern char lbl_1_data_1EE68[];
extern char lbl_1_data_1EE5C[];
}

GET_META(vvInstanced_getMetaObject, 62, igGroup_getMetaObject, fn_1_E9364, fn_1_17E9C4,
         lbl_1_data_1EE68, 0x28, fn_1_17E620, fn_1_17EA18, fn_1_17EB38, lbl_1_data_1EE5C)
