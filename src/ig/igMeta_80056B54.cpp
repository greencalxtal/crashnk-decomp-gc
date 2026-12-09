// Engine unit .text 0x80056B54..0x80056B84: passes an object to an engine helper.
#include "ig/ig_object.h"

extern "C" void fn_8001E8F0(igContext*, void*);

extern "C" void fn_80056B54(void* self) {
    fn_8001E8F0(lbl_802329D0, self);
}
