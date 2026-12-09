// Engine unit .text 0x80056B24..0x80056B54: passes an object to an engine helper.
#include "ig/ig_object.h"

extern "C" void fn_8001E8CC(igContext*, void*);

extern "C" void fn_80056B24(void* self) {
    fn_8001E8CC(lbl_802329D0, self);
}
