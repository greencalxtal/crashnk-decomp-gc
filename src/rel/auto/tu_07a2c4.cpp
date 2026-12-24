// main_rel unit .text 0x7A2C4-0x7A2CC
#include "dolphin/types.h"

extern "C" void* fn_1_7A288(void* self);

// Tail call: the sub-object one word before self.
extern "C" void* fn_1_7A2C4(void* self) {
    return fn_1_7A288((char*)self - 4);
}
