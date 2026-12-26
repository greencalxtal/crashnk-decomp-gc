// Engine unit .text 0x80056AE8..0x80056B18: passes an object to an engine helper.
#include "ig/ig_object.h"

extern "C" void* fn_8001E860(igContext*, void*);

extern "C" void* fn_80056AE8(void* self) {
    return fn_8001E860(lbl_802329D0, self);
}
