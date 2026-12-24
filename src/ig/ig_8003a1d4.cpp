// ig unit .text 0x8003A1D4-0x8003A208: pass a float through a stack slot to vtable slot 0x80.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_8003A1D4(void* self, float f) {
    float tmp = f;
    ((igObjectVt*)self)->v0x080(&tmp);
}
