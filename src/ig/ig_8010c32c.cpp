// ig unit .text 0x8010C32C..0x8010C37C: static initializer registering a
// global object (1 function).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8024031C;
extern void* lbl_80240310;
void fn_8010C37C();
void __register_global_object(void* object, void* dtor, void* table);
}

extern "C" void fn_8010C32C();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_8010C32C;
#pragma force_active off

extern "C" void fn_8010C32C() {
    lbl_8024031C = 0;
    __register_global_object(&lbl_8024031C, (void*)fn_8010C37C, &lbl_80240310);
}
