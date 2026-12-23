// REL unit .text 0x169840..0x1698AC: pushes a value on the front of the list
// at (self+4)->+0x30.

#include "rel/vv_inlines.h"

extern "C" void fn_1_169840(char* self, void* data) {
    pushFront(*(List**)(*(char**)(self + 4) + 0x30), data);
}
